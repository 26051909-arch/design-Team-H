#include "Field.h"
#include"Trader.h"
#include"GhostY.h"
#include"GhostT.h"
#include"DorobouY.h"
#include"DorobouT.h"
#include"Born.h"
#include"Menou.h"


// ステージごとの幽霊生成フラグ
bool g_stage1GhostCreated = false;
bool g_stage2GhostCreated = false;
bool g_stage3GhostCreated = false;
bool g_stage4GhostCreated = false;
bool g_stage5GhostCreated = false;


// ステージごとの盗人Y生成フラグ
bool g_stage1DorobouYCreated = false;
bool g_stage2DorobouYCreated = false;
bool g_stage3DorobouYCreated = false;
bool g_stage4DorobouYCreated = false;
bool g_stage5DorobouYCreated = false;



// ステージごとの盗人T生成フラグ
bool g_stage1DorobouTCreated = false;
bool g_stage2DorobouTCreated = false;
bool g_stage3DorobouTCreated = false;
bool g_stage4DorobouTCreated = false;
bool g_stage5DorobouTCreated = false;




//ステージごとの骨生成フラグ
bool g_stage1BornCreated = false;
bool g_stage2BornCreated = false;
bool g_stage3BornCreated = false;
bool g_stage4BornCreated = false;
bool g_stage5BornCreated = false;




//ステージごとのメノウ生成フラグ
bool g_stage1MenouCreated = false;
bool g_stage2MenouCreated = false;
bool g_stage3MenouCreated = false;
bool g_stage4MenouCreated = false;
bool g_stage5MenouCreated = false;



// 迷路のマップデータ（0:空, 1:床, 2~6:壁, 7~10:移動口）
static int mazeData1[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,4 ,4, 4 ,4 ,4 ,4 ,4,15},
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 , 1 ,1 ,1 ,1 ,1,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 , 3 ,3 ,3 ,3 ,3,2 },
};

static int mazeData2[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,2 ,4 ,4 ,7 ,4 ,4 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,16,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,2 ,1 ,1 ,1 ,1 ,1 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2},
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2,2,2,2,2,2,2 ,2 ,2 ,3 ,3 ,8 ,3 ,3 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData3[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,17,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,3 ,3 ,8 ,3 ,3 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData4[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,2 ,2 ,2 ,2 ,4 ,4 ,7 ,4 ,4 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,18,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData5[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,12,3 ,3 ,3 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,19,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,3 ,3 ,8 ,3 ,3 ,2 ,2 ,2 ,2 ,2 },
};







static int mazeData60[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,20,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,12,3 ,3 ,2 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData61[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData70[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData71[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData80[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData81[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData90[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData91[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData100[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData101[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData140[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData141[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData150[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,8 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,8 ,3 ,3 ,2 },
};


static int mazeData999[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};



int g_currentStage = 1;

int GetMapTile(int stage, int row, int col) {
    if (row < 0 || row >= MAP_HEIGHT || col < 0 || col >= MAP_WIDTH) return 1;

    switch (stage) {
    case 1: return mazeData1[row][col];
    case 2: return mazeData2[row][col];
    case 3: return mazeData3[row][col];
    case 4: return mazeData4[row][col];
    case 5: return mazeData5[row][col];

    case 60: return mazeData60[row][col];
    case 61: return mazeData61[row][col];
    case 70: return mazeData70[row][col];
    case 71: return mazeData71[row][col];
    case 80: return mazeData80[row][col];
    case 81: return mazeData81[row][col];

    case 90: return mazeData90[row][col];
    case 91: return mazeData91[row][col];
    case 100: return mazeData100[row][col];
    case 101: return mazeData101[row][col];
    case 140: return mazeData140[row][col];
    case 141: return mazeData141[row][col];
    case 150: return mazeData150[row][col];
    case 999: return mazeData999[row][col];
    default: return 1;
    }
}

// コンストラクタ
Field::Field() : Base(eType_Field) {
    m_img = COPY_RESOURCE("MapTip", CImage);


    m_stage5CharacterCreated = false; // フラグ初期化
   
}

void Field::Update() {



    // ステージ1のキャラクターなどの生成
    if (g_currentStage == 1)
    {
        if (!g_stage1GhostCreated)
        {
            new GhostY(CVector2D(640, 768), GhostY::eDirection_Right);
            g_stage1GhostCreated = true;
        }

        if (!g_stage1DorobouYCreated)
        {
            new DorobouY(CVector2D(640, 500), DorobouY::eDirection_Right);
            g_stage1DorobouYCreated = true;
        }


        if (!g_stage1DorobouTCreated)
        {
            new DorobouT(CVector2D(1600, 300), DorobouT::eDirection_Ushiro);
            g_stage1DorobouTCreated = true;
        }


        if (!g_stage1BornCreated)
        {
            new Born(CVector2D(640, 300));
            g_stage1BornCreated = true;
        }

        if (!g_stage1MenouCreated)
        {
            new Menou(CVector2D(300, 300));
            g_stage1MenouCreated = true;
        }
    }


    // ステージ2のキャラクターなどの生成
    if (g_currentStage == 2)
    {
        

        if (!g_stage2MenouCreated)
        {
            new Menou(CVector2D(960, 600));
            new Menou(CVector2D(960, 500));
            new Menou(CVector2D(960, 650));
            new Menou(CVector2D(960, 530));
            new Menou(CVector2D(960, 570));

            g_stage2MenouCreated = true;
        }
    }
   


    // ステージ3の幽霊を生成
    if (g_currentStage == 3){
        if (!g_stage3GhostCreated)
        {
            new GhostT(CVector2D(300, 300), GhostT::eDirection_Mae);

            // 生成済みにする
            g_stage3GhostCreated = true;
        }
        if (!g_stage3MenouCreated) {

            /*new Menou(CVector2D(960, 530));
            new Menou(CVector2D(960, 630));
            g_stage3MenouCreated = true;*/
        }
    }


    if (g_currentStage == 5) {
        // ★ ステージ5に入ったら1体だけ商人を作成
        if (!m_stage5CharacterCreated) {

            new Trader(CVector2D(960, 248));
            m_stage5CharacterCreated = true;
        }
    }
    else {
        // ★ ステージ5を出たらフラグをリセット（次にステージ5へ戻った時再作成できるようにする）
        m_stage5CharacterCreated = false;
    }

    
}

int Field::GetTip(const CVector2D& pos) {
    int col = (int)(pos.x / MAP_TIP_SIZE);
    int row = (int)(pos.y / MAP_TIP_SIZE);

    return GetMapTile(g_currentStage, row, col);
}
// 当たり判定チェック（1, 7から10 はすり抜けOK）
int Field::CollisionPoint(const CVector2D& pos) {
    int t = GetTip(pos);

    if (t == 1 || t == 7 || t == 8 || t == 9 || t == 10) {
        return 0; // すり抜けOK
    }

    return 1; // それ以外の壁は押し戻す
}

int Field::CollisionRect(const CVector2D& pos, const CRect& rect) {
    CRect r = CRect(
        pos.x + rect.m_left,
        pos.y + rect.m_top,
        pos.x + rect.m_right,
        pos.y + rect.m_bottom
    );
    int t;
    t = CollisionPoint(CVector2D(r.m_left, r.m_top));
    if (t != 0) return t;
    t = CollisionPoint(CVector2D(r.m_right, r.m_top));
    if (t != 0) return t;
    t = CollisionPoint(CVector2D(r.m_left, r.m_bottom));
    if (t != 0) return t;
    t = CollisionPoint(CVector2D(r.m_right, r.m_bottom));
    if (t != 0) return t;

    return 0;
}

void Field::Draw() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {

            int t = GetMapTile(g_currentStage, i, j);
            if (t == 0) continue;

            int drawTile = t;
            if (t == 9) {
                drawTile = 9; // ドア(9,10)を床の見た目で描画
            }

            int TILES_PER_ROW = 6;
            int texX = (drawTile % TILES_PER_ROW) * 32;
            int texY = (drawTile / TILES_PER_ROW) * 32;

            m_img.SetRect(texX, texY, texX + 32, texY + 32);
            m_img.SetSize(MAP_TIP_SIZE, MAP_TIP_SIZE);
            m_img.SetPos(CVector2D(j * MAP_TIP_SIZE, i * MAP_TIP_SIZE));

            m_img.Draw();
        }
    }
}