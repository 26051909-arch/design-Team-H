#include "Base/Base.h"
#include"Game/Opening.h"
#include"Game/Player.h"
#include"Game/PSlash.h"
#include"Game/GhostY.h"
#include"Game/GhostT.h"
#include"Game/Geninn.h"
#include"Game/GNormalSlash.h"
#include"Game/GTobuSlash.h"
#include"Game/GRotateSlash.h"
#include"Game/Fire.h"
#include"Game/DorobouY.h"
#include"Game/DorobouT.h"
#include"Game/DSlash.h"
#include"Game/Trader.h"
#include"Game/Born.h"
#include"Game/Hair.h"
#include"Game/Menou.h"
#include"Game/UI.h"
#include"Game/Blood.h"
#include"Game/Inventory.h"
#include"Game/Arow.h"
#include"Game/Splash.h"
#include"Game/PGuard.h"
#include"Game/GGuard.h"
#include"Game/Talk.h"
#include"Game/Ending.h"
#include"Game/EndingList.h"
#include"Result/GameResult.h"
#include"Game/Ranking.h"
#include"Title/Title.h"
#include"Game/Heal.h"

#include"Game/Field.h"

void MainLoop(void) {
	//--------------------------------------------------------------
	//ゲーム中の動きはここに書く
	//ゲーム中はこの関数_を1秒間に60回呼び出している
	//--------------------------------------------------------------
	Base::CheckKillAll();
	Base::UpdateAll();
	Base::CollisionAll();
	Base::DrawAll();
}

void Init(void)
{


	GL::ChangeFullScreen(true);
	glClearColor(1.0, 1.0, 1.0, 1.0);

	glEnable(GL_DEPTH_TEST);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_BLEND);//ブレンドの有効化
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	//固定シェーダー用
	glDisable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	glEnable(GL_ALPHA_TEST);

	CFPS::SetFPS(DEFAULT_FPS);
	//フレーム制御初期化
	CFPS::Init();
	//ボタンの設定
	CInput::Init();
	CInput::SetButton(0, CInput::eButton1, 'Z');
	CInput::SetButton(0, CInput::eButton2, 'X');
	CInput::SetButton(0, CInput::eButton3, 'C');
	CInput::SetButton(0, CInput::eButton4, 'V');
	CInput::SetButton(0, CInput::eButton5, VK_SPACE);
	CInput::SetButton(0, CInput::eButton7, VK_TAB);
	CInput::SetButton(0, CInput::eButton10, VK_RETURN);
	CInput::SetButton(0, CInput::eUp,'W');
	CInput::SetButton(0, CInput::eDown, 'S');
	CInput::SetButton(0, CInput::eLeft, 'A');
	CInput::SetButton(0, CInput::eRight, 'D');
	CInput::SetButton(0, CInput::eMouseL, VK_LBUTTON);
	CInput::SetButton(0, CInput::eMouseR, VK_RBUTTON);
	CInput::SetButton(0, CInput::eMouseC, VK_MBUTTON);
	CInput::SetButton(0, CInput::eShift, VK_SHIFT);




	//マウス非表示
//	CInput::ShowCursor(false);
//	CInput::SetMouseInside(true);
	CInput::Update();
	CInput::Update();


	//ライト設定
	CLight::SetType(0, CLight::eLight_Direction);
	CLight::SetPos(0, CVector3D(0, 200, 200));
	CLight::SetDir(0, CVector3D(0, -1, 0.5).GetNormalize());
	CLight::SetColor(1, CVector3D(0.4f, 0.4f, 0.4f), CVector3D(0.6f, 0.6f, 0.6f));



	CLight::SetFogParam(CVector4D(1, 1, 1, 1), 1200, 1400);

	//カメラ初期化
	CCamera::GetCamera()->LookAt(CVector3D(5, 5, 5),
		CVector3D(0, 0, 0),
		CVector3D(0.0, 1.0, 0.0));

	SetCurrentDirectory("data");



	CShader::GetInstance("StaticMesh");
	CShader::GetInstance("SkinMesh");
	CSound::GetInstance();
	CLight::Init();


	//-----------------------------------------------------
	//初期化の命令を書く
	//ゲーム起動時に一度だけ呼ばれる
	//-----------------------------------------------------
	
	//松下
	ADD_RESOURCE("Player", CImage::CreateImage("Image/Player/HitoSprite(3).png", Player::_anim_data, 128, 128));
	ADD_RESOURCE("Trader", CImage::CreateImage("Image/Shouninn/ShouninnSprite.png", Trader::_anim_data, 128, 128));
	ADD_RESOURCE("Ghost", CImage::CreateImage("Image/Ghost/BoureiSprite.png", GhostY::_anim_data, 128, 128));
	ADD_RESOURCE("Ghost", CImage::CreateImage("Image/Ghost/BoureiSprite.png", GhostT::_anim_data, 128, 128));
	ADD_RESOURCE("Geninn", CImage::CreateImage("Image/Geninn/GeninnSprite.png", Geninn::_anim_data, 128, 128));
	ADD_RESOURCE("GNormalSlash", CImage::CreateImage("Image/Geninn/GNormalSlash.png", GNormalSlash::_anim_data, 96, 96));
	ADD_RESOURCE("GTobuSlash", CImage::CreateImage("Image/Geninn/GTobuSlash.png", GTobuSlash::_anim_data, 96, 96));
	ADD_RESOURCE("GRotateSlash", CImage::CreateImage("Image/Geninn/GRotateSlash.png", GRotateSlash::_anim_data, 96, 96));
	ADD_RESOURCE("PGuard", CImage::CreateImage("Image/Player/PGuard.png", PGuard::_anim_data, 96, 96));
	ADD_RESOURCE("GGuard", CImage::CreateImage("Image/Geninn/GGuard.png", GGuard::_anim_data, 96, 96));


	ADD_RESOURCE("Fire", CImage::CreateImage("Image/Ghost/HinotamaSprite.png", Fire::_anim_data, 128, 128));
	ADD_RESOURCE("Dorobou", CImage::CreateImage("Image/Dorobou/DorobouSprite.png", DorobouY::_anim_data, 128, 128));
	ADD_RESOURCE("PSlash", CImage::CreateImage("Image/Player/PSlash.png", PSlash::_anim_data, 128, 128));
	ADD_RESOURCE("DSlash", CImage::CreateImage("Image/Dorobou/DSlash.png", DSlash::_anim_data, 128, 128));
	ADD_RESOURCE("Blood", CImage::CreateImage("Image/Effect/BloodSprite.png", DSlash::_anim_data, 128, 48));
	ADD_RESOURCE("Splash", CImage::CreateImage("Image/Player/Splash.png", Splash::_anim_data, 128, 128));
	ADD_RESOURCE("Heal", CImage::CreateImage("Image/Effect/Heal.png", Heal::_anim_data, 128, 128));




	ADD_RESOURCE("UI_Attack", CImage::CreateImage("Image/UI/攻撃.png"));
	ADD_RESOURCE("UI_Guard", CImage::CreateImage("Image/UI/守る.png"));
	ADD_RESOURCE("UI_Dash", CImage::CreateImage("Image/UI/ダッシュ1.png"));
	ADD_RESOURCE("UI_Item", CImage::CreateImage("Image/UI/持ち物.png"));
	ADD_RESOURCE("UI_Return", CImage::CreateImage("Image/UI/戻る.png"));

	ADD_RESOURCE("HairBorn", CImage::CreateImage("Image/Born/髪有り骨.png"));
	ADD_RESOURCE("Born", CImage::CreateImage("Image/Born/髪無し骨.png"));

	//アイテム
	ADD_RESOURCE("Hasami", CImage::CreateImage("Image/Item/Hasami.png"));
	ADD_RESOURCE("Yumiya", CImage::CreateImage("Image/Item/Yumiya.png"));
	ADD_RESOURCE("Water", CImage::CreateImage("Image/Item/Mizu.png"));
	ADD_RESOURCE("Medicine", CImage::CreateImage("Image/Item/Kusuri.png"));
	ADD_RESOURCE("Menou", CImage::CreateImage("Image/Item/Menou.png"));
	ADD_RESOURCE("Hair", CImage::CreateImage("Image/Item/KamiSiro.png"));
	ADD_RESOURCE("Arow", CImage::CreateImage("Image/Item/Ya.png"));
	ADD_RESOURCE("Arow2", CImage::CreateImage("Image/Item/YaU.png"));



	//会話用アニメーション
	ADD_RESOURCE("Stand_Player", CImage::CreateImage("Image/Player/PlayerKaiwa.png", Talk::_player_anim_data, 925, 1766));
	ADD_RESOURCE("Stand_Trader", CImage::CreateImage("Image/Shouninn/ShouninnKaiwa.png", Talk::_trader_anim_data, 925, 2013));
	ADD_RESOURCE("Stand_Genin", CImage::CreateImage("Image/Geninn/GeninnKaiwa.png", Talk::_genin_anim_data, 925, 1968));

	//会話用吹き出し
	ADD_RESOURCE("Fukidashi", CImage::CreateImage("Image/UI/Fukidashi.png"));

	//オープニング画像
	ADD_RESOURCE("Opening", CImage::CreateImage("Image/Opening/Opening1.png"));

	//画像
	// エンディング画像
	ADD_RESOURCE("Ending1", CImage::CreateImage("Image/Ending/Ending1.png"));
	ADD_RESOURCE("Ending2", CImage::CreateImage("Image/Ending/Ending2.png"));
	ADD_RESOURCE("Ending3", CImage::CreateImage("Image/Ending/Ending3.png"));
	ADD_RESOURCE("Ending4", CImage::CreateImage("Image/Ending/Ending4.png"));
	ADD_RESOURCE("GameResult", CImage::CreateImage("Image/Ending/ResultHaikei.png"));

	//タイトル画像
	ADD_RESOURCE("Rashomon", CImage::CreateImage("Image/Title/Rashoumonn.png"));
	ADD_RESOURCE("TitleRain", CImage::CreateImage("Image/Title/RainSprite.png", Title::_anim_data, 1200, 675));
	ADD_RESOURCE("TitleName", CImage::CreateImage("Image/Title/fude_羅生門.png"));
	ADD_RESOURCE("TitleGround", CImage::CreateImage("Image/Title/pngwing.com.png"));
	ADD_RESOURCE("Tree1", CImage::CreateImage("Image/Title/tree1.png"));
	ADD_RESOURCE("Human1", CImage::CreateImage("Image/Title/Human1.png"));
	ADD_RESOURCE("Human2", CImage::CreateImage("Image/Title/Human2.png"));


	//エンディング一覧
	ADD_RESOURCE("EndingList1", CImage::CreateImage("Image/EndingList/Ending1E.png"));
	ADD_RESOURCE("EndingList2", CImage::CreateImage("Image/EndingList/Ending2E.png"));
	ADD_RESOURCE("EndingList3", CImage::CreateImage("Image/EndingList/Ending3E.png"));
	ADD_RESOURCE("EndingList4", CImage::CreateImage("Image/EndingList/Ending4E.png"));
	



	//フォント
	ADD_RESOURCE("TitleFont", CFont::CreateInstance("TitleFont", "C:\\Windows\\Fonts\\msgothic.ttc", 32));
	ADD_RESOURCE("MyFont", CFont::CreateInstance("MyFont", "Font/x12y16pxMaruMonica.ttf", 24));
	ADD_RESOURCE("MyFont36", CFont::CreateInstance("MyFont36", "Font/x12y16pxMaruMonica.ttf", 36));
	ADD_RESOURCE("MyFont48", CFont::CreateInstance("MyFont48", "Font/x12y16pxMaruMonica.ttf", 48));
	ADD_RESOURCE("MyFont60", CFont::CreateInstance("MyFont60", "Font/x12y16pxMaruMonica.ttf", 60));
	ADD_RESOURCE("MyFont72", CFont::CreateInstance("MyFont72", "Font/x12y16pxMaruMonica.ttf", 72));


	



	//音楽
	// 1. 読み込み（戻り値やログがあるなら確認すると原因特定しやすいです）
	SOUND("BGM")->Load("Sound/BGM/仮BGM.mp3", 1);

	
	
	SOUND("BossBGM")->Load("Sound/BGM/ボスBGM.mp3", 1); //ファイル名を合わせる



	// 2. 再生（ループ再生の引数 true も意図通りか確認）
	SOUND("BGM")->Play(true);


	//new Player(CVector2D(960, 600), Player::eDirection_Mae);
	//new UI();

	new Title();





	//汲田
	// ① 画像リソースの読み込み ("MapTip" という名前で登録)
	ADD_RESOURCE("MapTip", CImage::CreateImage("Image/Field/new-Tiles/YukaTile.png"));

	// ② フィールドの生成（これが ① より下に書かれているかチェック！）
	//new Field();

	//new Inventory();







}


void Release()
{

	CMultiThread::ClearInstance();
	CSound::ClearInstance();
	CResourceManager::ClearInstance();
}

static void ResizeCallback(GLFWwindow* window, int w, int h)
{
	glViewport(0, 0, w, h);

	//画面解像度変動
	CCamera::GetCamera()->SetSize((float)w, (float)h);
	//画面解像度固定
	//CCamera::GetCamera()->SetSize(SCREEN_WIDTH, SCREEN_HEIGHT);

	CCamera::GetCamera()->Viewport(0, 0, (float)w, (float)h);
	CCamera::GetCurrent()->Perspective(DtoR(60.0), (float)w / (float)h, 0.5, 1000.0);

	glfwGetWindowPos(window, &GL::window_x, &GL::window_y);
	GL::UpdateWindowRect(GL::window_x, GL::window_y, w, h);
	CInput::UpdateClipCursor(true);

}
static void WheelCallback(GLFWwindow* _window, double _offsetx, double _offsety) {
	CInput::AddMouseWheel((int)_offsety);

}
static void PosCallback(GLFWwindow* _window, int x, int y) {
	GL::window_x = x;
	GL::window_y = y;
	GL::UpdateWindosRect(x, y, GL::window_width, GL::window_height);
	CInput::UpdateClipCursor(true);

}
static void FocusCallback(GLFWwindow* _window, int f) {
	CInput::UpdateClipCursor(f);
	GL::focus = f;
}

static void error_callback(int error, const char* description)
{
	printf("Error: %s\n", description);
}

//フルスクリーン?ウインドウモードの切り替え
//Alt+Enterで切り替える
void CheckFullScreen() {
	static int key_enter = 0;
	int key_enter_buf = key_enter;
	if (key_enter_buf ^ (key_enter = glfwGetKey(GL::window, GLFW_KEY_ENTER)) && key_enter && (glfwGetKey(GL::window, GLFW_KEY_LEFT_ALT) || glfwGetKey(GL::window, GLFW_KEY_RIGHT_ALT))) {
		GL::ChangeFullScreen(!GL::full_screen);
	}
}

int __main(int* argcp, char** argv) {
	// メモリリーク検出
	//	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF | _CRTDBG_CHECK_ALWAYS_DF);
	//_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	//　.dllのパス指定
	char path[256];
	GetCurrentDirectory(256, path);
	strcat_s(path, 255, "\\dll");
	SetDllDirectory(path);

	//OpenGL4.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	glfwSetErrorCallback(error_callback);
	if (!glfwInit()) return -1;
	//	glutInit(argcp, argv);

	GL::window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Simple", nullptr, nullptr);
	glfwGetWindowSize(GL::window, &GL::window_width, &GL::window_height);
	glfwGetWindowPos(GL::window, &GL::window_x, &GL::window_y);

	glfwSetFramebufferSizeCallback(GL::window, ResizeCallback);
	glfwSetScrollCallback(GL::window, WheelCallback);
	glfwSetWindowFocusCallback(GL::window, FocusCallback);
	glfwSetWindowPosCallback(GL::window, PosCallback);
	if (!GL::window) {
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(GL::window);
	glfwSwapInterval(VSYNC);
	ResizeCallback(GL::window, SCREEN_WIDTH, SCREEN_HEIGHT);

	GLenum err = glewInit();
	if (err == GLEW_OK) {
		printf("%s\n", glewGetString(GLEW_VERSION));
	}
	else {
		printf("%s\n", glewGetErrorString(err));
		getchar();
		return -1;
	}
	HDC glDc = wglGetCurrentDC();
	GL::hWnd = WindowFromDC(glDc);
	
	//前面ボーダー無し
	//SetWindowLong(GL::hWnd, GWL_STYLE, WS_MAXIMIZE);
	//SetWindowPos(GL::hWnd, HWND_TOP, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SWP_SHOWWINDOW);
	Init();


	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);
	LARGE_INTEGER time_buf;
	QueryPerformanceCounter(&time_buf);
	float fps = 0;
	while (!glfwWindowShouldClose(GL::window)) {
		CheckFullScreen();
		CInput::Update();
		//各バッファーをクリア
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		MainLoop();
		//FONT_T()->Draw(0, 32, 1, 0, 0, "fps:%3d", (int)CFPS::GetFPS(), (int)fps);



		glfwSwapBuffers(GL::window);
		CFPS::Wait();

		glfwPollEvents();
		if (glfwGetKey(GL::window, GLFW_KEY_ESCAPE)) {
			GL::isQuit = true;
			glfwSetWindowShouldClose(GL::window, GL_TRUE);
		}

	}

	glfwTerminate();

	Release();
	return 0;
}

INT WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR argv, INT argc)
{
	return __main(&__argc, __argv);
}

int main(int argc, char** argv)
{
	return __main(&argc, argv);
}
