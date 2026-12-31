/* main:0x123908. The address of CamManager (= m_PlCamera, offset 0) stays in $s0 over the call although nothing uses it; so a use behind the call was still there when registers were counted and is gone later.
   Excluded: `if (cam) { }`, the test of m_Mode with return, a getter with NULL, an empty switch (all without $s0); an empty for leaves code. */
void pl00::checkPlCamera() {
    cPlCamera *cam = &CamManager.m_PlCamera;
    if (CamManager.isCk_CamClass(1) && cam) {
    }
}
