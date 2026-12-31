# `Cloth` (0x2ad238 to 0x2ae390)

All match but `calcForce` (0x2ad748, 1,316 bytes, 93%): `process/parked/Cloth/calcForce__5Cloth.cpp` says what is missing.
- The six numbers at 0x3c238c (parts of a frame, power and damping of a spring, gravity, drag of the air, greatest force) are read through inline functions that return a reference: a plain variable
  and a `struct` both give another order or one shared base.
- `init`, last loop: a counter, an index and a pointer to the data beside each other (`data++, no++, i++`), else the counter does not run down.
- `getPoint` is `y * (m_DivX + 1) + x`, in this order.
- `hitCapsule`, `hitBall` and `moveOut` are called by `R0_wait` of `cOl0c`, `cOl1c`, `cOl30` and by `cOm57`. `m_Push` ends at 0x1020; what the last 0x10 bytes of the class are is not known.
