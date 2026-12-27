# `cCollisionUtils` (0x2bb3f0 to 0x2bdb70): complete

- An address that is compared with itself in `operator=` (`beq $s0, $a2` between two places of the stack) means an inline function that gets the vector by reference from another inline function;
  a base register for a whole group of locals means one inline function with these locals.
- `ObbCheckObb` returns `bool`.
