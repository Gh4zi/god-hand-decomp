#include <new>
#include "cNowLoading.h"
#include "cCockpit.h"
#include "cTaskManager.h"

static void nowLoadingTask();

static u8 IsRun = 0;
static u8 IsEnd = 0;
static cNowLoading TheNowLoading;
cNowLoading *NowLoading = &TheNowLoading;

void cNowLoading::init() {
    IsEnd = 0;
    IsRun = 0;
}

void cNowLoading::executeTask() {
    if (!IsRun) {
        IsRun = 1;
        GlobalTask.execute(nowLoadingTask, -1);
    }
}

void cNowLoading::exitTask() {
    IsEnd = 1;
}

static void nowLoadingTask() {
    getCockpit()->m_Loading.roomInit();
    while (1) {
        getCockpit()->m_Loading.move();
        getCockpit()->m_Loading.trans();
        if (IsEnd && IsRun) {
            IsRun = 0;
            IsEnd = 0;
            GlobalTask.m_pTask->exit();
        }
        GlobalTask.sleep(1);
    }
}
