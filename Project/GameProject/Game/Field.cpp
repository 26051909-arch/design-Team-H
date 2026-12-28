#include "Field.h"
#include"Trader.h"
#include"GhostY.h"
#include"GhostT.h"
#include"DorobouY.h"
#include"DorobouT.h"
#include"Born.h"
#include"Menou.h"
#include"Geninn.h"


// ステージごとの幽霊Y生成フラグ
bool g_stage1GhostYCreated = false;
bool g_stage2GhostYCreated = false;
bool g_stage3GhostYCreated = false;
bool g_stage4GhostYCreated = false;
bool g_stage16GhostYCreated = false;
bool g_stage17GhostYCreated = false;
bool g_stage18GhostYCreated = false;
bool g_stage19GhostYCreated = false;
bool g_stage110GhostYCreated = false;
bool g_stage111GhostYCreated = false;
bool g_stage26GhostYCreated = false;
bool g_stage27GhostYCreated = false;
bool g_stage28GhostYCreated = false;
bool g_stage29GhostYCreated = false;
bool g_stage210GhostYCreated = false;
bool g_stage211GhostYCreated = false;


// ステージごとの幽霊T生成フラグ
bool g_stage16GhostTCreated = false;
bool g_stage17GhostTCreated = false;
bool g_stage18GhostTCreated = false;
bool g_stage19GhostTCreated = false;
bool g_stage110GhostTCreated = false;
bool g_stage111GhostTCreated = false;
bool g_stage26GhostTCreated = false;
bool g_stage27GhostTCreated = false;
bool g_stage28GhostTCreated = false;
bool g_stage29GhostTCreated = false;
bool g_stage210GhostTCreated = false;
bool g_stage211GhostTCreated = false;



// ステージごとの盗人Y生成フラグ
bool g_stage1DorobouYCreated = false;
bool g_stage2DorobouYCreated = false;
bool g_stage3DorobouYCreated = false;
bool g_stage4DorobouYCreated = false;
bool g_stage5DorobouYCreated = false;
bool g_stage16DorobouYCreated = false;
bool g_stage17DorobouYCreated = false;
bool g_stage18DorobouYCreated = false;
bool g_stage19DorobouYCreated = false;
bool g_stage110DorobouYCreated = false;
bool g_stage111DorobouYCreated = false;
bool g_stage26DorobouYCreated = false;
bool g_stage27DorobouYCreated = false;
bool g_stage28DorobouYCreated = false;
bool g_stage29DorobouYCreated = false;
bool g_stage210DorobouYCreated = false;
bool g_stage211DorobouYCreated = false;






// ステージごとの盗人T生成フラグ
bool g_stage1DorobouTCreated = false;
bool g_stage2DorobouTCreated = false;
bool g_stage3DorobouTCreated = false;
bool g_stage4DorobouTCreated = false;
bool g_stage5DorobouTCreated = false;
bool g_stage16DorobouTCreated = false;
bool g_stage17DorobouTCreated = false;
bool g_stage18DorobouTCreated = false;
bool g_stage19DorobouTCreated = false;
bool g_stage110DorobouTCreated = false;
bool g_stage111DorobouTCreated = false;
bool g_stage26DorobouTCreated = false;
bool g_stage27DorobouTCreated = false;
bool g_stage28DorobouTCreated = false;
bool g_stage29DorobouTCreated = false;
bool g_stage210DorobouTCreated = false;
bool g_stage211DorobouTCreated = false;





//ステージごとの骨生成フラグ
bool g_stage1BornCreated = false;
bool g_stage2BornCreated = false;
bool g_stage3BornCreated = false;
bool g_stage4BornCreated = false;
bool g_stage5BornCreated = false;
bool g_stage16BornCreated = false;
bool g_stage17BornCreated = false;
bool g_stage18BornCreated = false;
bool g_stage19BornCreated = false;
bool g_stage110BornCreated = false;
bool g_stage111BornCreated = false;
bool g_stage26BornCreated = false;
bool g_stage27BornCreated = false;
bool g_stage28BornCreated = false;
bool g_stage29BornCreated = false;
bool g_stage210BornCreated = false;
bool g_stage211BornCreated = false;





//ステージごとのメノウ生成フラグ
bool g_stage1MenouCreated = false;
bool g_stage2MenouCreated = false;
bool g_stage3MenouCreated = false;
bool g_stage4MenouCreated = false;
bool g_stage5MenouCreated = false;
bool g_stage16MenouCreated = false;
bool g_stage17MenouCreated = false;
bool g_stage18MenouCreated = false;
bool g_stage19MenouCreated = false;
bool g_stage110MenouCreated = false;
bool g_stage111MenouCreated = false;
bool g_stage26MenouCreated = false;
bool g_stage27MenouCreated = false;
bool g_stage28MenouCreated = false;
bool g_stage29MenouCreated = false;
bool g_stage210MenouCreated = false;
bool g_stage211MenouCreated = false;



//下人の生成フラグ
bool g_stage1GeninnCreated = false;
bool g_stage999GeninnCreated = false;


// 迷路のマップデータ（0:空, 1:床, 2~6:壁, 7~10:移動口）
static int mazeData1[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 , 4 ,4 ,15,4 ,4,2},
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
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,4 ,4 ,7 ,4 ,4 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,32,2 ,2 },
    {2 ,2 ,2 ,2 ,2, 2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,3 ,3 ,8 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData3[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,3 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,33 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,8 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData4[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,2 ,2 ,2 ,2 ,4 ,4 ,7 ,4 ,4 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,34,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData5[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,12,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,35,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,3 ,3 ,8 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData16[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,7 ,4 ,2 ,2 ,2 ,4 ,4 ,4 ,20,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,13,4 ,4 ,14,1 ,1 ,6 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,5 ,1 ,1 ,12,11,1 ,1 ,6 },
    {2 ,27,27,27,27,27,27,27,25,1 ,1 ,6 ,2 ,5 ,1 ,1 ,13,4 ,3 ,3 ,2 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,5 ,1 ,1 ,1 ,1 ,6 ,2 ,2 },
    {2 ,27,27,27,27,27,27,27,25,1 ,1 ,6 ,2 ,2 ,3 ,3 ,11,1 ,6 ,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,4 ,14,1 ,6 ,2 ,2 },
    {5 ,1 ,12,11,1 ,12,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 },
    {5 ,1 ,6 ,2 ,3 ,2 ,5 ,1 ,1 ,12,3 ,3 ,11,1 ,12,3 ,11,1 ,13,4 ,2 },
    {5 ,1 ,13,4 ,4 ,4 ,14,1 ,1 ,6 ,2 ,2 ,5 ,1 ,6 ,2 ,5 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,3 ,3 ,3 ,2 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData26[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,2 ,7 ,4 ,4 ,2 ,2 ,2 ,2 ,4 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,36,2 ,2 ,2 },
    {2 ,5 ,1 ,1 ,1 ,6 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,11,1 ,1 ,6 ,2 ,4 ,5 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,3 ,3 ,2 ,5 ,1 ,30,1 ,13,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,29,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,4 ,4 ,4 ,4 ,4 ,14,1 ,1 ,1 ,1 ,1 ,12,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,3 ,3 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,12,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,4 ,4 ,4 ,14,1 ,1 ,1 ,1 ,13,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData17[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,2 ,2 ,2 ,2 ,2 ,7 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,21,4 ,4 ,2 },
    {2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,4 ,4 ,4 ,4 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,3 ,3 ,11,1 ,1 ,1 ,6 },
    {2 ,3 ,11,1 ,12,2 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,6 },
    {2 ,2 ,5 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,6 },
    {2 ,4 ,14,1 ,6 ,5 ,1 ,28,1 ,26,25,1 ,13,2 ,2 ,4 ,14,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,6 ,5 ,1 ,6 ,11,1 ,1 ,1 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,12,2 },
    {5 ,1 ,1 ,1 ,6 ,5 ,1 ,13,14,1 ,1 ,1 ,12,2 ,2 ,11,1 ,1 ,1 ,6 ,2 },
    {5 ,1 ,1 ,27,4 ,14,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,25,1 ,1 ,6 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,12,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 },
};

static int mazeData27[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,21,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,12,27,3 ,3 ,27,27,27,3 ,3 ,27,27,27,3 ,3 ,27,27,25,1 ,6 },
    {5 ,1 ,30,1 ,13,14,1 ,1 ,1 ,13,14,1 ,1 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,29,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,14,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,12,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,12,11,1 ,1 ,1 ,6 ,5 ,1 ,1 ,1 ,12,11,1 ,1 ,28,1 ,6 },
    {5 ,1 ,26,27,4 ,4 ,27,27,27,4 ,4 ,27,27,27,4 ,4 ,27,27,14,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData18[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,2 ,2 ,4 ,4 ,4 ,7 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,38,2 ,4 ,2 },
    {5 ,1 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {5 ,1 ,26,2 ,5 ,1 ,12,27,27,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {5 ,1 ,1 ,6 ,5 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {5 ,1 ,26,2 ,5 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {5 ,1 ,1 ,6 ,5 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {5 ,1 ,26,4 ,14,1 ,30,1 ,1 ,1 ,1 ,1 ,1,13,4 ,4 ,4 ,4 ,14 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,29,1 ,12,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,11,1 ,26,27,4 ,4 ,4 ,4 ,25,1 ,12,3 ,3 ,3 ,3 ,3 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};



//俺

static int mazeData28[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,7 ,4 ,2 ,2 ,4 ,4 ,4 ,4 ,4 ,4 ,22,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,6 ,5 ,1 ,1 ,13,14,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,26,11,1 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,28,1 ,6 },
    {5 ,1 ,1 ,30,1 ,1 ,13,14,1 ,1 ,12,3 ,3 ,11,1 ,12,11,1 ,30,1 ,6 },
    {2 ,3 ,3 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,5 ,1 ,6 ,5 ,1 ,30,1 ,6 },
    {2 ,4 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,6 ,5 ,1 ,30,1 ,6 },
    {10,1 ,6 ,2 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,6 ,3 ,4 ,2 ,3 ,5 ,1 ,6 },
    {5 ,1 ,6 ,2 ,2 ,4 ,2 ,5 ,1 ,1 ,12,11,1 ,13,14,1 ,13,4 ,14,1 ,6 },
    {5 ,1 ,13,4 ,14,1 ,13,14,1 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,3 ,3 ,11,1 ,12,3 ,3 ,3 ,2 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,2 ,3 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData19[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,23,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,12,27,27,27,27,27,27,27,27,27,27,3 ,3 ,3 ,3 ,3 ,11,1 ,6 },
    {5 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {10,1 ,30,1 ,12,3 ,3 ,3 ,3 ,27,3 ,11,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {2 ,3 ,5 ,1 ,6 ,2 ,2 ,2 ,5 ,1 ,13,5 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {2 ,4 ,14,1 ,13,4 ,4 ,4 ,14,1 ,1 ,30,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,6 ,2 ,4 ,2 ,2 ,14,1 ,6 },
    {2 ,3 ,11,1 ,1 ,12,11,1 ,1 ,1 ,12,5 ,1 ,13,14,1 ,13,14,1 ,1 ,6 },
    {2 ,2 ,5 ,1 ,12,2 ,2 ,3 ,11,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,2 ,5 ,1 ,6 ,2 ,2 ,2 ,5 ,1 ,6 ,5 ,1 ,1 ,12,11,1 ,12,3 ,3 ,2 },
    {2 ,2 ,2 ,8 ,2 ,2 ,2 ,2 ,2 ,3 ,2 ,2 ,3 ,3 ,2 ,2 ,3 ,2 ,2 ,2 ,2 },
};

static int mazeData29[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,4 ,4 ,4 ,2 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 ,39,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,30,1 ,1 ,28,1 ,1 ,1 ,13,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,30,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,12,3 ,3 ,11,1 ,30,1 ,1 ,1 ,30,1 ,1 ,6 ,3 ,3 ,3 ,11,1 ,6 },
    {5 ,1 ,13,4 ,4 ,4 ,27,14,1 ,1 ,1 ,30,1 ,1 ,6 ,2 ,2 ,2 ,5 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,6 ,4 ,4 ,4 ,5 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,30,1 ,1 ,1 ,30,1 ,6 },
    {5 ,1 ,26,27,27,27,27,11,1 ,1 ,1 ,29,1 ,1 ,30,1 ,1 ,1 ,29,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,11,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,2 ,3 ,3 ,3 ,3 ,8 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData110[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,31,40,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {5 ,1 ,12,27,27,27,27,25,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
    {10,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {2 ,3 ,5 ,1 ,12,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {2 ,4 ,14,1 ,13,4 ,4 ,4 ,2 ,3 ,3 ,3 ,3 ,3 ,11,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,4 ,4 ,14,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,28,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,11,1 ,12,3 ,11,1 ,12,11,1 ,12,3 ,3 ,5 ,1 ,6 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,3 ,2 ,5 ,1 ,6 ,2 ,2 ,5 ,1 ,6 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,5 ,1 ,6 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,8 ,2 ,2 ,2 ,2 ,2 ,2 ,3 ,2 ,2 ,2 ,2 ,3 ,2 },
};

static int mazeData210[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,7 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,31,40,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,2 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,12,3 ,3 ,3 ,3 ,3 ,3 ,3 ,11,1 ,6 },
    {5 ,1 ,28,1 ,1 ,1 ,12,11,1 ,1 ,6 ,2 ,2 ,2 ,4 ,4 ,4 ,2 ,5 ,1 ,6 },
    {10,1 ,30,1 ,1 ,1 ,6 ,2 ,11,1 ,6 ,2 ,2 ,5 ,1 ,1 ,1 ,6 ,5 ,1 ,6 },
    {2 ,3 ,2 ,3 ,11,1 ,6 ,2 ,5 ,1 ,6 ,2 ,2 ,5 ,1 ,1 ,1 ,6 ,5 ,1 ,6 },
    {2 ,2 ,2 ,2 ,2 ,3 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,14,1 ,1 ,1 ,13,14,1 ,6 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,6 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,4 ,14,1 ,6 ,2 ,2 ,11,1 ,1 ,1 ,12,3 ,3 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,6 ,2 ,2 ,5 ,1 ,1 ,1 ,6 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,2 ,2 ,8 ,3 ,3 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,2 ,2 ,2 ,2 },
};

static int mazeData111[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,7 ,4 ,4 ,4 ,4 ,4 ,31,31,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 },
    {5 ,1 ,12,11,1 ,12,3 ,11,1 ,1 ,29,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 },
    {5 ,1 ,13,2 ,3 ,2 ,2 ,2 ,11,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,13,4 ,4 ,2 },
    {5 ,1 ,1 ,6 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1, 1 ,1 ,9 },
    {5 ,1 ,12,4 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,12,3 ,3 ,3 ,11,1 ,12,3 ,3 ,2 },
    {5 ,1 ,29,1 ,13,4 ,4 ,4 ,14,1 ,1 ,13,4 ,2 ,2 ,5 ,1 ,6 ,2 ,2 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,14,1 ,6 ,2 ,2 ,2 },
    {5 ,1 ,12,3 ,27,27,25,1 ,1 ,1 ,1 ,26,27,4 ,14,1 ,1 ,6 ,2 ,2 ,2 },
    {5 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 },
    {5 ,1 ,6 ,2 ,3 ,3 ,11,1 ,12,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 },
    {2 ,3 ,2 ,2 ,2 ,2 ,2 ,8 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 },
};



static int mazeData211[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,2 ,2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 ,4 ,4 ,4 ,15,15,4 ,2 },
    {5 ,1 ,6 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,13,14,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {10,1 ,1 ,1 ,1 ,1 ,12,11,1 ,12,11,1 ,1 ,30,1 ,12,27,27,25,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,3 ,2 ,5 ,1 ,1 ,29,1 ,30,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,12,3 ,3 ,3 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,6 ,2 ,4 ,4 ,2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,30,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,6 ,5 ,1 ,1 ,6 ,4 ,4 ,4 ,4 ,27,27,11,1 ,30,1 ,1, 1 ,1 ,6 },
    {5 ,1 ,6 ,5 ,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,30,1 ,29,1 ,26,27,27,2 },
    {5 ,1 ,13,14,1 ,1 ,30,1 ,1 ,28,1 ,1 ,1 ,29,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,30,1 ,1 ,30,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,2 ,8 ,3 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

static int mazeData12[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,2 ,2 ,2 ,2 ,4 ,4 ,4 ,4 ,4 ,7 ,4 ,4 ,4 ,4 ,4 ,2 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,31,32,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,10,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,9 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 ,2 ,2 ,2 ,2 },
    {2 ,2 ,2 ,2 ,2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 ,2 ,2 ,2 ,2 },
};

static int mazeData999[MAP_HEIGHT][MAP_WIDTH] = {
    {2 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,2 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {5 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,6 },
    {2 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,3 ,2 },
};

int g_currentStage = 1;

// 商人の部屋に入った回数
int g_traderRoomEnterCount = 0;

int GetMapTile(int stage, int row, int col) {
    if (row < 0 || row >= MAP_HEIGHT || col < 0 || col >= MAP_WIDTH) return 1;

    switch (stage) {
    case 1: return mazeData1[row][col];
    case 2: return mazeData2[row][col];
    case 3: return mazeData3[row][col];
    case 4: return mazeData4[row][col];
    case 5: return mazeData5[row][col];

    case 16: return mazeData16[row][col];
    case 26: return mazeData26[row][col];
    case 17: return mazeData17[row][col];
    case 27: return mazeData27[row][col];
    case 18: return mazeData18[row][col];
    case 28: return mazeData28[row][col];

    case 19: return mazeData19[row][col];
    case 29: return mazeData29[row][col];
    case 110: return mazeData110[row][col];
    case 210: return mazeData210[row][col];
    case 111: return mazeData111[row][col];
    case 211: return mazeData211[row][col];

    case 12 : return mazeData12[row][col];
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

        if (!g_stage1BornCreated)
        {
            new Born(CVector2D(960, 700));
            new Born(CVector2D(100, 700));
            new Born(CVector2D(150, 700));
            new Born(CVector2D(200, 700));
            new Born(CVector2D(250, 700));
            new Born(CVector2D(300, 700));
            new Born(CVector2D(350, 700));
            new Born(CVector2D(400, 700));
            new Born(CVector2D(450, 700));
            new Born(CVector2D(500, 700));
            new Born(CVector2D(550, 700));
            new Born(CVector2D(600, 700));
            new Born(CVector2D(650, 700));
            new Born(CVector2D(700, 700));
            new Born(CVector2D(750, 700));
            new Born(CVector2D(800, 700));
            new Born(CVector2D(850, 700));
            new Born(CVector2D(900, 700));
            new Born(CVector2D(1000, 700));
            new Born(CVector2D(1050, 700));
            new Born(CVector2D(1100, 700));
            new Born(CVector2D(1150, 700));
            new Born(CVector2D(1200, 700));
            new Born(CVector2D(1300, 700));
            new Born(CVector2D(1400, 700));
            new Born(CVector2D(1500, 700));
            new Born(CVector2D(1600, 700));

            g_stage1BornCreated = true;
        }  


    }


    // ステージ2のキャラクターなどの生成
    if (g_currentStage == 2)
    {
        

        if (!g_stage2MenouCreated)
        {
            new Menou(CVector2D(860, 600));
           /* new Menou(CVector2D(960, 500));
            new Menou(CVector2D(960, 650));
            new Menou(CVector2D(960, 530));
            new Menou(CVector2D(960, 570));*/

            g_stage2MenouCreated = true;
        }
    }
   


    // ステージ3の幽霊を生成
    if (g_currentStage == 3){
        if (!g_stage3GhostYCreated)
        {
            new GhostY(CVector2D(800, 540), GhostY::eDirection_Right);

            // 生成済みにする
            g_stage3GhostYCreated = true;
        }
        if (!g_stage3MenouCreated) {

            new Menou(CVector2D(760, 830));
           
            g_stage3MenouCreated = true;
        }
    }



    // ステージ4の敵を生成
    if (g_currentStage == 4) {
        if (!g_stage4DorobouTCreated)
        {
            new DorobouT(CVector2D(1000, 540), DorobouT::eDirection_Mae);

            // 生成済みにする
            g_stage4DorobouTCreated = true;
        }
        if (!g_stage4MenouCreated) {

            new Menou(CVector2D(560, 630));

            g_stage4MenouCreated = true;
        }
    }


    if (g_currentStage == 5) {
        // ★ ステージ5に入ったら1体だけ商人を作成
        if (!m_stage5CharacterCreated) {

            // 商人の部屋に入った回数を増やす
            g_traderRoomEnterCount++;


            new Trader(CVector2D(900, 190));
            m_stage5CharacterCreated = true;
        }
    }
    else {
        // ★ ステージ5を出たらフラグをリセット（次にステージ5へ戻った時再作成できるようにする）
        m_stage5CharacterCreated = false;
    }


    //ステージ16
    if (g_currentStage == 16) {

        //泥棒Y生成
        if (!g_stage16DorobouYCreated) {
            new DorobouY(CVector2D(1700, 184), DorobouY::eDirection_Right);
            g_stage16DorobouYCreated = true;
        }

        //幽霊Y
        if (!g_stage16GhostYCreated) {
            new GhostY(CVector2D(184, 1012), GhostY::eDirection_Right);
            new GhostY(CVector2D(300, 644), GhostY::eDirection_Left);
            new GhostY(CVector2D(180, 184), GhostY::eDirection_Left);
            g_stage16GhostYCreated = true;
        }

        //骨
        if (!g_stage16BornCreated) {
            new Born(CVector2D(1748, 250));
            new Born(CVector2D(137, 920));
            g_stage16BornCreated = true;
        }

        //メノウ
        if (!g_stage16MenouCreated) {
            new Menou(CVector2D(1260, 990));
            new Menou(CVector2D(184, 167));
            g_stage16MenouCreated = true;
        }
    }


    //ステージ17
    if (g_currentStage == 17) {

        //泥棒Y
        if (!g_stage17DorobouYCreated) {
            new DorobouY(CVector2D(1060, 737), DorobouY::eDirection_Right);
            g_stage17DorobouYCreated = true;
        }


        //泥棒T
        if (!g_stage17DorobouTCreated) {
            new DorobouT(CVector2D(598, 806), DorobouT::eDirection_Mae);
            g_stage17DorobouTCreated = true;
        }

        //幽霊Y
        if (!g_stage17GhostYCreated) {
            new GhostY(CVector2D(1520, 735), GhostY::eDirection_Left);
            g_stage17GhostYCreated = true;
        }

        //幽霊T
        if (!g_stage17GhostTCreated) {
            new GhostT(CVector2D(210, 806), GhostT::eDirection_Ushiro);
            new GhostT(CVector2D(1612, 254), GhostT::eDirection_Mae);
            g_stage17GhostTCreated = true;
        }

        //骨
        if (!g_stage17BornCreated) {
            new Born(CVector2D(410, 331));
            new Born(CVector2D(774, 610));
            g_stage17BornCreated = true;
        }

        //メノウ
        if (!g_stage17MenouCreated) {
            new Menou(CVector2D(1336, 247));
            new Menou(CVector2D(968, 894));
            g_stage17MenouCreated = true;
        }


    }


    //ステージ18
    if (g_currentStage == 18) {
        
        //泥棒T
        if (!g_stage18DorobouTCreated) {
            new DorobouT(CVector2D(850, 552), DorobouT::eDirection_Mae);
            //new DorobouT(CVector2D(784, 630), DorobouT::eDirection_Ushiro);
            g_stage18DorobouTCreated = true;
        }

        //幽霊Y
        if (!g_stage18GhostYCreated) {
            new GhostY(CVector2D(800, 1014), GhostY::eDirection_Right);
            g_stage18GhostYCreated = true;
        }

        //幽霊T
        if (!g_stage18GhostTCreated) {
            new GhostT(CVector2D(140, 199), GhostT::eDirection_Mae);
            g_stage18GhostTCreated = true;
        }


        //骨
        if (!g_stage18BornCreated) {
            new Born(CVector2D(782, 950));
            new Born(CVector2D(232, 139));
            g_stage18BornCreated = true;
        }

        //メノウ
        if (!g_stage18MenouCreated) {
            new Menou(CVector2D(1796, 169));
            new Menou(CVector2D(508, 786));
            g_stage18MenouCreated = true;
        }
    }


    //ステージ19
    if (g_currentStage == 19) {

        //幽霊Y
        if (!g_stage19GhostYCreated) {
            new GhostY(CVector2D(140, 734), GhostY::eDirection_Right);
            g_stage19GhostYCreated = true;
        }

        //幽霊T
        if (!g_stage19GhostTCreated) {
            new GhostT(CVector2D(876, 766), GhostT::eDirection_Ushiro);
            g_stage19GhostTCreated = true;
        }


        //泥棒Y
        if (!g_stage19DorobouYCreated) {
            //new DorobouY(CVector2D(140, 734), DorobouY::eDirection_Left);
            new DorobouY(CVector2D(1472, 918), DorobouY::eDirection_Right);
            g_stage19DorobouYCreated = true;
        }


        //骨
        if (!g_stage19BornCreated) {
            new Born(CVector2D(968, 582));
            new Born(CVector2D(1152, 950));
            g_stage19BornCreated = true;
        }


        //メノウ
        if (!g_stage19MenouCreated) {
            new Menou(CVector2D(1152, 300));
            new Menou(CVector2D(1796, 196));
            g_stage19MenouCreated = true;
        }


    }


    //ステージ10
    if (g_currentStage == 110) {

        //幽霊Y
        if (!g_stage110GhostYCreated) {
            new GhostY(CVector2D(784, 264), GhostY::eDirection_Left);
            new GhostY(CVector2D(784, 739), GhostY::eDirection_Right);
            g_stage110GhostYCreated = true;
        }


        //泥棒Y
        if (!g_stage110DorobouYCreated) {
            new DorobouY(CVector2D(140, 647), DorobouY::eDirection_Left);
            g_stage110DorobouYCreated = true;
        }

        //泥棒T
        if (!g_stage110DorobouTCreated) {
            new DorobouT(CVector2D(1334, 863), DorobouT::eDirection_Mae);
            g_stage110DorobouTCreated = true;
        }

        //骨
        if (!g_stage110BornCreated) {
            new Born(CVector2D(140, 697));
            new Born(CVector2D(1060, 786));
            g_stage110BornCreated = true;
        }

        //メノウ
        if (!g_stage110MenouCreated) {
            new Menou(CVector2D(1796, 970));
            g_stage110MenouCreated = true;
        }
    }


    //ステージ11
    if (g_currentStage == 111) {

        //幽霊Y
        if (!g_stage111GhostYCreated) {
            new GhostY(CVector2D(692, 734), GhostY::eDirection_Right);
            new GhostY(CVector2D(324, 192), GhostY::eDirection_Left);
            g_stage111GhostYCreated = true;
        }


        //幽霊T
        if (!g_stage111GhostTCreated) {
            new GhostT(CVector2D(140, 592), GhostT::eDirection_Mae);
            g_stage111GhostTCreated = true;
        }

        //泥棒Y
        if (!g_stage111DorobouYCreated) {
            new DorobouY(CVector2D(1244, 918), DorobouY::eDirection_Left);
            g_stage111DorobouYCreated = true;
        }


        //泥棒T
        if (!g_stage111DorobouTCreated) {
            new DorobouT(CVector2D(1517, 684), DorobouT::eDirection_Mae);
            g_stage111DorobouTCreated = true;
        }


        //骨
        if (!g_stage111BornCreated) {
            new Born(CVector2D(140, 140));
            new Born(CVector2D(1428, 756));
            g_stage111BornCreated = true;
        }

        //メノウ
        if (!g_stage111MenouCreated) {
            new Menou(CVector2D(1152, 664));
            new Menou(CVector2D(1336, 204));
            g_stage111MenouCreated = true;
        }
    }


    //ステージ26
    if (g_currentStage == 26) {

        //幽霊Y
        if (!g_stage26GhostYCreated) {
            new GhostY(CVector2D(600, 920), GhostY::eDirection_Left);
            g_stage26GhostYCreated = true;
        }


        //幽霊T
        if (!g_stage26GhostTCreated) {
            new GhostT(CVector2D(876, 403), GhostT::eDirection_Ushiro);
            g_stage26GhostTCreated = true;
        }

        //骨
        if (!g_stage26BornCreated) {
            new Born(CVector2D(320, 204));
            new Born(CVector2D(1060, 878));
            g_stage26BornCreated = true;
        }


        //メノウ
        if (!g_stage26MenouCreated) {
            new Menou(CVector2D(430, 224));
            new Menou(CVector2D(692, 306));
            g_stage26MenouCreated = true;
        }
    }


    //ステージ27
    if (g_currentStage == 27) {


        //幽霊Y
        if (!g_stage27GhostYCreated) {
            new GhostY(CVector2D(1152, 183), GhostY::eDirection_Left);
            new GhostY(CVector2D(1152, 265), GhostY::eDirection_Left);
            new GhostY(CVector2D(232, 923), GhostY::eDirection_Right);
            new GhostY(CVector2D(232, 999), GhostY::eDirection_Right);
            g_stage27GhostYCreated = true;
        }


        //泥棒T
        if (!g_stage27DorobouTCreated) {
            new DorobouT(CVector2D(692, 641), DorobouT::eDirection_Ushiro);
            new DorobouT(CVector2D(1152, 729), DorobouT::eDirection_Mae);
            g_stage27DorobouTCreated = true;
        }


        //骨
        if (!g_stage27BornCreated) {
            new Born(CVector2D(416, 582));
            new Born(CVector2D(1612, 398));
            g_stage27BornCreated = true;
        }

        //メノウ
        if (!g_stage27MenouCreated) {
            new Menou(CVector2D(140, 413));
            new Menou(CVector2D(324, 689));
            g_stage27MenouCreated = true;
        }
    }


    //ステージ28 担当汲田　右下完成
    if (g_currentStage == 28) {

        //幽霊Y
        if (!g_stage28GhostYCreated) {
            new GhostY(CVector2D(140, 920), GhostY::eDirection_Right);
            new GhostY(CVector2D(140, 1010), GhostY::eDirection_Right);
            new GhostY(CVector2D(1400, 185), GhostY::eDirection_Right);
            g_stage28GhostYCreated = true;
        }

        //幽霊T
        if (!g_stage28GhostTCreated) {
            new GhostT(CVector2D(1330, 200), GhostT::eDirection_Ushiro);
            new GhostT(CVector2D(1610, 200), GhostT::eDirection_Mae);
            g_stage28GhostTCreated = true;
        }


        //泥棒Y
        if (!g_stage28DorobouYCreated) {
            new DorobouY(CVector2D(1472, 830), DorobouY::eDirection_Left);
            new DorobouY(CVector2D(1472, 920), DorobouY::eDirection_Right);
            g_stage28DorobouYCreated = true;
        }


        //骨
        if (!g_stage28BornCreated) {
            new Born(CVector2D(1800, 432));
            g_stage28BornCreated = true;
        }


        //メノウ
        if (!g_stage28MenouCreated) {
            new Menou(CVector2D(240, 310));
            g_stage28MenouCreated = true;
        }


    }



    //ステージ29 担当汲田　右下完成
    if (g_currentStage == 29) {

        //幽霊Y
        if (!g_stage29GhostYCreated) {
            new GhostY(CVector2D(400, 1010), GhostY::eDirection_Left);


            new GhostY(CVector2D(840, 330), GhostY::eDirection_Left);
            new GhostY(CVector2D(840, 550), GhostY::eDirection_Right);
            g_stage29GhostYCreated = true;
        }

        //幽霊T
        if (!g_stage29GhostTCreated) {
            new GhostT(CVector2D(1150, 600), GhostT::eDirection_Ushiro);
            new GhostT(CVector2D(1250, 600), GhostT::eDirection_Mae);
            g_stage29GhostTCreated = true;
        }


        //泥棒Y
        if (!g_stage29DorobouYCreated) {
            new DorobouY(CVector2D(1472, 830), DorobouY::eDirection_Left);
            new DorobouY(CVector2D(400, 270), DorobouY::eDirection_Left);
            new DorobouY(CVector2D(400, 360), DorobouY::eDirection_Left);
            g_stage29DorobouYCreated = true;
        }

        //泥棒T
        if (!g_stage29DorobouTCreated) {
            new DorobouT(CVector2D(400, 180), DorobouT::eDirection_Mae);
            g_stage29DorobouTCreated = true;
        }


        //骨
        if (!g_stage29BornCreated) {
            new Born(CVector2D(600, 420));
            new Born(CVector2D(880, 140));
            g_stage29BornCreated = true;
        }


        //メノウ
        if (!g_stage29MenouCreated) {

            new Menou(CVector2D(400, 650));
            new Menou(CVector2D(1530, 680));

            g_stage29MenouCreated = true;
        }


    }


    //ステージ210
    if (g_currentStage == 210) {
        

        //幽霊T
        if (!g_stage210GhostTCreated) {
            new GhostT(CVector2D(1336, 617), GhostT::eDirection_Mae);
            new GhostT(CVector2D(1406, 677), GhostT::eDirection_Mae);
            new GhostT(CVector2D(1476, 737), GhostT::eDirection_Mae);
            new GhostT(CVector2D(324, 433), GhostT::eDirection_Ushiro);
            g_stage210GhostTCreated = true;

        }

        //泥棒T
        if (!g_stage210DorobouTCreated) {
            new DorobouT(CVector2D(506, 200), DorobouT::eDirection_Mae);
            g_stage210DorobouTCreated = true;
        }


        //骨
        if (!g_stage210BornCreated) {
            new Born(CVector2D(1249, 776));
            g_stage210BornCreated = true;
        }

        //メノウ
        if (!g_stage210MenouCreated) {
            new Menou(CVector2D(140, 413));
            new Menou(CVector2D(876, 682));
            g_stage210MenouCreated = true;
        }
    }

    

 

    //ステージ211 担当汲田　右上
    if (g_currentStage == 211) {

        //幽霊Y(横移動)

        if (!g_stage211GhostYCreated) {
            new GhostY(CVector2D(400, 880), GhostY::eDirection_Right);
            new GhostY(CVector2D(960, 920), GhostY::eDirection_Right);
            g_stage211GhostYCreated = true;
        }



        //泥棒Y
        if (!g_stage211DorobouYCreated) {
            new DorobouY(CVector2D(540, 180), DorobouY::eDirection_Left);
            new DorobouY(CVector2D(540, 270), DorobouY::eDirection_Left);
            new DorobouY(CVector2D(1640, 460), DorobouY::eDirection_Right);
            new DorobouY(CVector2D(1640, 735), DorobouY::eDirection_Left);
            g_stage211DorobouYCreated = true;
        }


        //骨
        if (!g_stage211BornCreated) {
            new Born(CVector2D(420, 690));


            new Born(CVector2D(1640, 540));


            g_stage211BornCreated = true;
        }


        //メノウ
        if (!g_stage211MenouCreated) {
            new Menou(CVector2D(148, 125));
            new Menou(CVector2D(789, 320));
            new Menou(CVector2D(1800, 880));
            new Menou(CVector2D(1546, 194));
            g_stage211MenouCreated = true;
        }

    }

	//ステージ999 ボスステージ
    if (g_currentStage == 999) {
            
        
        
        if (!g_stage999GeninnCreated){
                new Geninn(CVector2D(960, 540));
                g_stage999GeninnCreated = true;
        }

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