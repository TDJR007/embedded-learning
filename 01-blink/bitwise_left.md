# Claude's Explanation on Bitwise

Let's go back to basics on `<<` — it's genuinely simple once you see it in binary, not decimal.

**`<<` is "shift left" — it moves bits over, padding with zeros.**

`1 << 2` means: take the number 1 in binary, and shift every bit 2 positions to the left.

```
1  in binary:  0000 0001
1 << 2:        0000 0100   (that's decimal 4)
1 << 3:        0000 1000   (that's decimal 8)
```

Each shift-left doubles the value — shifting is literally how binary multiplication by powers of 2 works under the hood. `1 << n` is a fast, idiomatic way to say "give me a number with only bit number `n` turned on, everything else off." That's it. No polish notation, no stack trickery needed here — that's a different data structure/parsing concept entirely, don't let it bleed into this.

So `1 << LED_PIN` where `LED_PIN = 2` gives you `0000 0100` — a mask with just bit 2 lit up. Why do we want that? Because the register is 32 pins crammed into one 32-bit number, one bit per pin. You can't say "turn on pin 2" in plain English to hardware — you have to hand it a 32-bit value where only pin 2's bit is set, and the hardware knows "ah, bit 2 is high, that means pin 2."

**Your Welly/VLAN connection isn't a coincidence, by the way** — subnet masks are the *exact same bit-shifting logic*. A `/24` mask is `1111 1111.1111 1111.1111 1111.0000 0000` — bits shifted to mark "these positions matter, these don't." Same mental model, different domain. Good pattern-matching on your part.

---

**Now the race condition paragraph, slower:**

Imagine the "naive" way (read-modify-write) instead of the atomic register:

```
currentValue = read();      // Step A: read the whole register, e.g. 0000 0000
currentValue |= newBit;     // Step B: flip bit 2 on IN YOUR LOCAL COPY → 0000 0100
write(currentValue);        // Step C: write that whole copy back to hardware
```

The danger: between Step A and Step C, if something else (an interrupt firing, a different part of your code) also touches that same register — say it turns pin 5 on — your Step C just **overwrites it back off**, because your `currentValue` copy was taken *before* that happened. You didn't mean to turn pin 5 off, you didn't even touch pin 5 in your code — but because you wrote the *entire* register based on a stale snapshot, you accidentally stomped someone else's change. That's the "race" — two pieces of code racing to update the same shared thing, and whoever writes last wins, erasing the other's work.

**Why the SET/CLEAR register trick avoids this entirely:**
`GPIO_OUT_W1TS_REG` doesn't ask you to read anything first. You just say "set bit 2," full stop — one instruction, no snapshot, no stale copy possible. The hardware itself handles "only touch bit 2, leave everything else exactly as it is." There's no window of time where a race could sneak in, because there's no read-then-write gap at all — it's one atomic (indivisible) operation.

This is the same category of problem as two people editing a shared Google Sheet cell at the same time without realizing it — except here it's two parts of a chip's execution flow instead of two humans, and the fix is "don't take a snapshot in the first place" instead of "add a lock."