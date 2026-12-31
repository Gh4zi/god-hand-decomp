# emCloth (0x2de980 to 0x2e0ad8)

All match. Causes: `m_pGravity`, `m_pDamping` are set behind `m_pCollision`; the kinds without wind (`Em23`, `Em66`) set `m_pBody` in front of `m_CollisionNum`, the others behind it;
in `OBJ_ID_EM52` the call of `ClothInit` stands once behind the `if`, in `OBJ_ID_EM56` once in each arm.
There is no fetching of a joint and its `PEN_INFO` here, so nothing for the six FAKE places of `clothMove.cpp`.
