#include"GameResult.h"


using Clock = std::chrono::steady_clock;

static Clock::time_point startTime;
static Clock::time_point endTime;

static bool timerStarted = false;
static bool timerStopped = false;


// タイマー開始
void StartGameTimer()
{
    startTime = Clock::now();

    timerStarted = true;
    timerStopped = false;
}


// タイマー停止
void StopGameTimer()
{
    if (timerStarted && !timerStopped)
    {
        endTime = Clock::now();
        timerStopped = true;
    }
}


// 経過時間を秒で取得
int GetGameTime()
{
    if (!timerStarted)
        return 0;

    Clock::time_point currentTime;

    if (timerStopped)
        currentTime = endTime;
    else
        currentTime = Clock::now();

    return (int)std::chrono::duration_cast<
        std::chrono::seconds
    >(currentTime - startTime).count();
}