/* main:0x123908. the address of CamManager stays in $s0 over the call although nothing uses it; next: an inline getter of m_PlCamera whose result is tested. */
void pl00::checkPlCamera() {
    cPlCamera *cam = &CamManager.m_PlCamera;
    if (CamManager.isCk_CamClass(1) && cam) {
    }
}
