# HideModelMgr

- All written; only `move` (0x307b28, 3,784 bytes) is open, `process/parked/HideModelMgr/`: only registers differ.
- `isGameObj(*ppObj)` with the pointer read again for the cast behind it: `cGameObj *pObj = (cGameObj *)*ppObj;` inside the `if` gives the copy of the pointer in front of the tests of the id.
