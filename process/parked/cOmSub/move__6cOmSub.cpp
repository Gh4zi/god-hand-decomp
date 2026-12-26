/* move__6cOmSub, 85.3%, 33 of 34. A table with the type of the functions themselves stops the compiler (varasm.c:2449), as does a cast to the same type; another return type (u32) compiles.
   Left: a branch, ours has bnel where the game has beqz and b. Next: the test and "return 0" the other way round. */

int cOmSub::move() {
    if (m_pParts) {
        typedef u32 (cOmSub::*FUNC)();
        FUNC func[] = { (FUNC)&cOmSub::move1, (FUNC)&cOmSub::move2, (FUNC)&cOmSub::move3 };
        return (this->*func[m_Type])();
    }
    return 0;
}
