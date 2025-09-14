//代做：
//胜利与失败图片




/*
创建新项目（空项目）
导入素材
游戏场景

*/

#include <stdio.h>
#include <graphics.h>
#include<time.h>
#include "tools.h"
#include"vector2.h"
#include<math.h>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")//收集阳光的音效




#define wid 900//界面宽
#define hig 600//界面高
#define zm_max 30//总共僵尸数


enum { maotao, gongcheng,fengye, zhiwucount};//植物种类

IMAGE bg;//背景
IMAGE tool;//上工具栏
IMAGE card[zhiwucount];//植物卡片素材,从0开始
IMAGE* zhiwu[zhiwucount+1][20];//植物动态素材地址，zhiwucount0代表毛桃，1代表贡橙,2代表枫叶，3代表枫叶攻击模式
IMAGE imgtaotao;


bool gamerun = 1;//游戏开始/结束状态
int xway;//背景图片最左端距离窗口长度
int nowx, nowy;//选中植物后鼠标位置
int icard;//鼠标所选中的植物,0不存在，1代表毛桃，2代表贡橙
int Sunshine = 100;//阳光数
int cost[zhiwucount+1] = { 0,100,150,100 };//植物花费
int bloods[zhiwucount + 1] = { 0,90,120,200 };//植物血量




struct struzhiwu//某种植物的全部信息
{
	int type;//植物种类，1代表毛桃，2代表贡橙, 3代表枫叶
	int frameindex;//帧数号
	int blood;//血量
	bool catched;//是否正在被吃
	int deadTimer;//死亡计数器
	int catchs;//在被几个奶龙吃
	int catcher[10];//被哪个奶龙吃
	int status;//状态（枫叶状态1代表攻击）

	int timer;//计时器
	int x, y;//位置

	int shootTime;
};

struct taotao//阳光-桃桃
{
	int x, y;//阳光当前位置
	//int FrameIndex;
	int desty;//目标位置y坐标
	bool used;//是否在使用
	int timer;
	float xoff;
	float yoff;

	float t;//贝塞曲线时间点0.。1
	vector2 p1, p2, p3, p4;//结构体
	vector2 pCur;//当前位置
	float speed;
	int status;
};

struct zm {   //创建奶龙
	int  x, y;//当前位置
	int frameIndex;//帧序数
	bool used;//是否正在被使用
	int  speed;//速度
	int row;//所在道路
	int blood;//血量
	bool dead;//是否没血了
	bool eating;//是否在吃
};

struct bullet {  //创建子弹
	int x, y;//当前位置
	int row;//所在的第几条路
	bool used;//是否正在被调用
	int speed;//速度
	bool blast;//是否发生爆炸
	int frameIndex;//帧数
};

struct bullet orgbullet[40];//橙子普通子弹库
IMAGE imageOrgBulletNormal;//普通橙子子弹图片
IMAGE imageOrgBulletNormalBlast[4];//普通橙子子弹爆炸图片
struct zm zms[20];//创建奶龙池，用于调用奶龙
IMAGE ZM[20];//创建奶龙图片
IMAGE ZMdead[10];//创建奶龙死亡图片
IMAGE ZMeat[10];//创建奶龙吃的图片
IMAGE ZMstand[8];//创建奶龙站立的图片

struct taotao balls[20];//阳光储存池，用于调用阳光

struct struzhiwu map[5][9];//草地格子

enum { Went, Win, Lose };
int Killcount;//打败的奶龙数
int zmcount;//奶龙出现个数
int gamestatus;//游戏状态

enum {SUNSHINE_DOWN , SUNSHINE_GROUND , SUNSHINE_COLLECT , SUNSHINE_PRODUCT};//阳光状态

//判断文件是否存在
bool fileExist(const char* name)
{
	FILE* fp = fopen(name, "r");
	if (fp == NULL)
	{
		return false;
	}
	else
	{
		fclose(fp);
		return true;
	}
}

//初始化
void gameinit()//数据加载
{
	char name[64];
	//加载游戏背景图
	loadimage(&bg, "res/bg.png");

	//加载植物栏
	loadimage(&tool, "res/tool.png");
	
	//把所有数组的值都初始化成0
	memset(zhiwu, 0, sizeof(zhiwu));
	memset(map, 0, sizeof(map));
	memset(balls, 0, sizeof(balls));
	memset(zms, 0, sizeof(zms));
	memset(orgbullet, 0, sizeof(orgbullet));

	Killcount = 0;
	zmcount = 0;
	gamestatus = 0;

	//初始化奶龙图片
	for (int i = 0; i < 20; i++) {
		sprintf_s(name, sizeof(name), "res/zm/%d.png", i + 1);
		loadimage(&ZM[i], name);
	}

	//加载奶龙正常死亡图片
	for (int i = 0; i < 10; i++) {
		sprintf_s(name, sizeof(name), "1/zm_dead/ZombieDie/ZombieDie (1).png",i+1);
		loadimage(&ZMdead[i], name);
	}

	//加载奶龙吃的图片
	for (int i = 0; i < 10; i++) {
		sprintf_s(name, sizeof(name), "1/zm_eat/%d.png", i + 1);
		loadimage(&ZMeat[i], name);
	}

	//加载奶龙站立的图片
	for (int i = 0; i < 8; i++) {
		sprintf_s(name, sizeof(name), "1/zm_stand/%d.png", i + 1);
		loadimage(&ZMstand[i], name);
	}

	//加载阳光图片
	loadimage(&imgtaotao, "res/taotao.png");

	//加载植物图片
	for (int i = 0; i < zhiwucount; i++)
	{
		sprintf_s(name, sizeof(name), "res/card/card%d.png", i + 1);
		loadimage(&card[i], name);//加载植物卡牌
		for (int j = 0; j < 20; j++)
		{
			sprintf_s(name, sizeof(name), "res/zhiwu/%d/%d.png", i + 1,j+1);
			if (fileExist(name))//判断是否文件里这个位置有图片
			{
				zhiwu[i][j] = new IMAGE;
				loadimage(zhiwu[i][j], name);//加载每一张用到的植物帧，先储存着
				if (i == 2) {
					sprintf_s(name, sizeof(name), "res/zhiwu/%d/%d.png", i + 2, j + 1);
					if (fileExist(name))
					{
						zhiwu[i+1][j] = new IMAGE;
						loadimage(zhiwu[i+1][j], name);
					}
				}
			}
			else
			{
				break;
			}
		}

	}

	//加载普通橙子子弹图片
	loadimage(&imageOrgBulletNormal, "res/jingong/gongcheng/ball.png");

	//加载普通橙子子弹爆炸图片
	loadimage(&imageOrgBulletNormalBlast[3], "res/jingong/gongcheng/off.png");
	for (int i = 0; i < 3; i++) {
		float k = (i + 1) * 0.2;
		loadimage(&imageOrgBulletNormalBlast[i], "res/jingong/gongcheng/off.png", imageOrgBulletNormalBlast[3].getwidth() * k, imageOrgBulletNormalBlast[3].getheight() * k,true);
	}

	icard = 0;//初始化为零，表示没有选中植物

	srand(time(NULL));//创建随机数种子

	//创建游戏窗口 
	initgraph(wid, hig,1);

	//设置阳光字体
	LOGFONT f;
	gettextstyle(&f);
	f.lfHeight = 30;
	f.lfWeight = 15;
	strcpy(f.lfFaceName, "Segoe UI Black");
	f.lfQuality = ANTIALIASED_QUALITY;//这一行是设置数字的抗锯齿效果
	settextstyle(&f);
	setbkmode(TRANSPARENT);
	setcolor(BLACK);

	
}

//收集阳光
void CollectSunshine(ExMessage *msg) {
	int count = sizeof(balls) / sizeof(balls[0]);
	
	//先找哪些阳光被使用了
	for (int i = 0; i < count; i++) {
		if (balls[i].used) {
			int x = balls[i].pCur.x;
			int y = balls[i].pCur.y;
			//判断是否是在点击阳光
			if (msg->x > x && msg->x<x + 26 && msg->y>y && msg->y < y + 27) {
				balls[i].status = SUNSHINE_COLLECT;
				mciSendString("play res/sunshine.mp3",0,0,0);//播放收集阳光的音乐
				balls[i].p1 = balls[i].pCur;
				balls[i].p4 = vector2(222, 25);
				balls[i].t = 0;
				float distance = dis(balls[i].p1 - balls[i].p4);
				float off = 8;
				balls[i].speed = 1.0 / (distance / off);
				break;
			}
		}
	}
}

//判断鼠标行为
void userclick()
{

	ExMessage msg;

	//创建一个状态量，抬起是0，按住是1
	static int status = 0;


	if (peekmessage(&msg))
	{
		if (msg.message == WM_LBUTTONDOWN)//按左键了
		{
			if (msg.x > 270 && msg.x < 270 + 63 * zhiwucount && msg.y < 85)//在选中植物卡牌
			{
				int index = (msg.x - 270) / 60;
				status = 1;
				icard = index + 1;//表示选中的是哪一个植物
				
			}
			else  {  //在收集阳光
				CollectSunshine(&msg);
			}
		}
		else if(msg.message==WM_MOUSEMOVE&&status==1)//按住左键且鼠标移动了
		{
			//更新实时位置
			nowx = msg.x;
			nowy = msg.y;

		}
		else if (msg.message == WM_LBUTTONUP)//左键抬起了
		{
			if (Sunshine>=cost[icard]&&(msg.x > 250 && msg.x < 990 && msg.y>70 && msg.y < 570))//在放置植物
			{
				int row = (msg.y - 70) / 100;
				int line = (msg.x - 250) / 82;
				if (map[row][line].type == 0)//判断是否此处已有植物
				{
					map[row][line].type = icard;
					map[row][line].blood = bloods[icard];
					map[row][line].frameindex = 0;
					map[row][line].x = 250 + line * 82+10;
					map[row][line].y = 70 + row * 100 + 15;
					map[row][line].deadTimer = 0;
					map[row][line].shootTime = 0;
					map[row][line].catchs = 0;
					map[row][line].catcher;
					map[row][line].status = 0;
					Sunshine -= cost[icard];
				}
				
			}
			icard = 0;//恢复为零，表示没选
			status =0;
		}
	}

}

//创建阳光
void creatSunshine()//安排阳光池下落位置
{
	static int count = 0;
	count++;
	if (count >= 120+rand()%40)//定时下落阳光
	{
		count = 0;
		int ballmax = sizeof(balls) / sizeof(balls[0]);
		int i;
		for (i = 0; i < ballmax && balls[i].used; i++);
		if (i >= ballmax)
		{
			return;
		}
		balls[i].used = true;
		balls[i].timer = 0;
		balls[i].status = SUNSHINE_DOWN;
		balls[i].t = 0;
		balls[i].p1 = vector2(250 + rand() % (800 - 250),90);
		balls[i].p4 = vector2(balls[i].p1.x, 100 + rand() % (500-100));
		int off = 10;
		float distance = balls[i].p4.y - balls[i].p1.y;
		balls[i].speed = 1.0 / (distance / off);
	}

	//向日葵
	int ballsMax = sizeof(balls) / sizeof(balls[0]);
	for (int i = 0;i < 5;i++) {
		for (int j = 0;j < 9;j++) {
			if (map[i][j].type == maotao + 1) {
				map[i][j].timer++;
				if (map[i][j].timer > 100+rand()%20 ){
					map[i][j].timer = 0;

					int k;
					for (k = 0;k < ballsMax && balls[k].used;k++);
						if (k >= ballsMax) return;
						balls[k].used = true;
						balls[k].p1 = vector2(map[i][j].x, map[i][j].y);
						int d = (100 + rand() % 50) * (rand() % 2 ? 1 : -1);
						balls[k].p4 = vector2(map[i][j].x + d, map[i][j].y);
						balls[k].p2 = vector2(balls[k].p1.x + d * 0.3, balls[k].p1.y - 100);
						balls[k].p3 = vector2(balls[k].p1.x + d * 0.7, balls[k].p1.y - 100);
						balls[k].status = SUNSHINE_PRODUCT;
						balls[k].speed = 0.05;
						balls[k].t = 0;
				}
			}
		}
	}
	

}


//更新阳光
void updatesunshine()
{
	int ballmax = sizeof(balls) / sizeof(balls[0]);
	for (int i = 0; i < ballmax; i++)
	{
		if (balls[i].used)
		{   
			//下落
			if (balls[i].status == SUNSHINE_DOWN) {
				struct taotao* sun = &balls[i];
				sun->t += sun->speed;
				sun->pCur = sun->p1 + sun->t * (sun->p4 - sun->p1);

				if (sun->t >= 1) {
					sun->status = SUNSHINE_GROUND;
					sun->timer = 0;
				}
			}
			//地面
			else if (balls[i].status == SUNSHINE_GROUND) {
				balls[i].timer++;
				if (balls[i].timer > 300) {
					balls[i].used = false;
					balls[i].timer = 0;
				}
			}
			//收集
			else if (balls[i].status == SUNSHINE_COLLECT) {
				struct taotao* sun = &balls[i];
				sun->t += sun->speed;
				sun->pCur = sun->p1 + sun->t * (sun->p4 - sun->p1);
				if (sun->t > 1) {
					sun->used = false;
					Sunshine += 30;
				}
			}
			//产生
			else if (balls[i].status == SUNSHINE_PRODUCT) {
				struct taotao* sun = &balls[i];
				sun->t += sun->speed;
				sun->pCur = calcBezierPoint(sun->t, sun->p1, sun->p2, sun->p3, sun->p4);
				if (sun->t > 1) {
					sun->status = SUNSHINE_GROUND;
					sun->timer = 0;
				}
			}
		//	if (balls[i].timer == 0)
		//	{
		//		balls[i].y += 5;
		//	}
		//	
		//	if (balls[i].y >= balls[i].desty)
		//	{
		//		
		//		balls[i].timer++;
		//		if (balls[i].timer > 100)
		//		{
		//			balls[i].used = false;
		//		}
		//	}
		//}
		//if (balls[i].xoff) {
		//	//设置阳光的偏移量
		//		float destY = 25;
		//		float destX = 222;
		//		float angle = atan((balls[i].y - destY) / (balls[i].x - destX));
		//		balls[i].xoff = 20* cos(angle);
		//		balls[i].yoff = 20* sin(angle);

		//	balls[i].x -= balls[i].xoff;
		//	balls[i].y -= balls[i].yoff;
		//	if (balls[i].y <destY || balls[i].x < destX) {
		//		balls[i].xoff = 0;
		//		balls[i].yoff = 0;
		//		Sunshine += 30;
		//	}
		}
	}
}

//创建僵尸
void createZM() {
	static int zmFre = 300;
	static int count = 0;
	count++;
	if (count > zmFre) {
		count = 0;
		zmFre = 200+rand() % 100 ;//随机时间生成僵尸
		int i;
		int ZMmax = sizeof(zms) / sizeof(zms[0]);
		for (i = 0; i < ZMmax ; i++) {
			if (zms[i].used==false) {
				memset(&zms[i], 0, sizeof(zms[0]));
				zms[i].used = true;
				zms[i].x = wid;
				zms[i].row = (0 + rand() % 5);
				zms[i].y = 150 + zms[i].row* 100;
				zms[i].speed = 1;
				zms[i].blood = 600;
				zms[i].dead = false;
				zms[i].eating = false;
				break;
			}
		}
	}

}

//更新僵尸状态，让僵尸动起来
void updateZM() {
	int zmMax = sizeof(zms) / sizeof(zms[0]);
	//更新僵尸位置
	for (int i = 0; i < zmMax; i++) {
		if (zms[i].used&&zms[i].blood>0) {
			zms[i].x -= zms[i].speed;
			if (zms[i].x < 140) {
				//printf("GAME OVER\n");
				//MessageBox(NULL, "over", "over", 0);//待优化
				//exit(0);//待优化
				gamestatus = Lose;

			}
		}
	}

	static int count2 = 0;
	count2++;
	if (count2 > 3) {
		count2 = 0;
		for (int i = 0; i < zmMax; i++) {
			if (zms[i].used) {
				if (zms[i].dead) {
					zms[i].frameIndex++;
					if (zms[i].frameIndex >= 10) {
						zms[i].used = false;
						Killcount ++;
						if (Killcount == zm_max) {
							gamestatus = Win;
						}
					}
				}
				else if (zms[i].eating) {
					zms[i].frameIndex = (zms[i].frameIndex + 1) % 10;
				}
				else {
					zms[i].frameIndex = (zms[i].frameIndex + 1) % 20;
				}
			}
		}
	}
	
}

//加载植物的下一帧
void updatezhiwu()
{
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (map[i][j].type > 0)
			{
				map[i][j].frameindex++;
				int zhiwutpye = map[i][j].type - 1;
				int index = map[i][j].frameindex;


				if (zhiwu[zhiwutpye][index] == NULL)
				{
					map[i][j].frameindex = 0;
				}
			}
		}
	}

	creatSunshine();//创建阳光
	updatesunshine();//更新数据
	updatesunshine();//两倍速
	
}

//创建了一个计时器，用于定时换植物帧
int gerDelay()
{
	static unsigned long long lastTime = 0;
	unsigned long long currentTime = GetTickCount();
	if (lastTime == 0)
	{
		lastTime = currentTime;
		return 0;
	}
	else
	{
		int ret = currentTime - lastTime;
		lastTime = currentTime;
		return ret;
	}
}

//判断僵尸是否受枫叶攻击
void  pounchcheck() {
	int zCount = sizeof(zms) / sizeof(zms[0]);
	for (int i = 0; i < zCount; i++) {
		if (zms[i].dead == true) {
			continue;
		}

		int  row = zms[i].row;
		int  temp = -1;
		for (int j = 0; j < 9; j++) {
			if (map[row][j].type != 3) {
				if (row != 0) {
					if (map[row - 1][j].type == 3) {
						temp = row - 1;
					}
				}
				if (row != 4) {
					if (map[row + 1][j].type == 3) {
						temp = row + 1;
					}
				}
			}
			else temp = row;


			if (temp == -1) {
				continue;
			}
			else {
				int x = 256 + j * 81;
				int x1 = x + 10 - 81;
				int x2 = x + 60 + 81;
				int x3 = zms[i].x;
				if (x3 > x1 && x3 < x2) {
					if (map[temp][j].status != 1) {
						map[temp][j].status = 1;
					}
					zms[i].blood -= 3;
					if (zms[i].blood <= 0) {
						zms[i].dead = true;
						zms[i].speed = 0;
						zms[i].frameIndex = 0;
					}
				}
			}
			temp = -1;
		}
	}
}

//发射橙子普通子弹
void shootOrgBulletNormal() {
	int directions[5] = { 0 };
	int zmCount = sizeof(zms) / sizeof(zms[0]);
	int bulletMax = sizeof(orgbullet) / sizeof(orgbullet[0]);
	int dangerX = wid - (ZM[0].getwidth())/3;
	for (int i = 0; i < zmCount; i++) {
		if (zms[i].used == true && zms[i].x < dangerX) {
			directions[zms[i].row]++;
		}
	}
	static int count = 0;
	count++;
	if (count > 50) {
		count = 0;


	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 9; j++) {
			if (map[i][j].type == gongcheng + 1&&directions[i]>0) {
				map[i][j].shootTime++;
				if (map[i][j].shootTime > 20) {
					map[i][j].shootTime = 0;
				}
					for (int k = 0; k < bulletMax; k++) {
						if (k < bulletMax && orgbullet[k].used == false) {
							orgbullet[k].used = true;
							orgbullet[k].row = i;
							orgbullet[k].speed = 10;
							orgbullet[k].blast = false;
							orgbullet[k].frameIndex = 0;
							orgbullet[k].x = 300 + j * 81;
							orgbullet[k].y = 100 + i * 95;
							break;
						}
					}
				}
			}
		}
	}
}


//子弹对僵尸的碰撞检测
void checkBulletZm() {
	int bCount = sizeof(orgbullet) / sizeof(orgbullet[0]);
	int zCount = sizeof(zms) / sizeof(zms[0]);
	for (int i = 0; i < bCount; i++) {
		if (orgbullet[i].used == true || orgbullet[i].blast == false) {
			for (int j = 0; j < zCount; j++) {
				if (zms[j].used == true) {
					int x1 = zms[j].x;
					int x2 = zms[j].x + 40;
					if (orgbullet[i].row == zms[j].row && orgbullet[i].x > x1 && orgbullet[i].x < x2 && zms[j].dead == false) {
						zms[j].blood -= 40;
						orgbullet[i].blast = true;
						orgbullet[i].speed = 0;
						if (zms[j].blood <= 0) {
							zms[j].dead = true;
							zms[j].speed = 0;
							zms[j].frameIndex = 0;
						}
						break;

					}
				}
			}
		}
	}
}


//僵尸对植物的碰撞检测
void checkZMZhiWu(){
	int zCount= sizeof(zms) / sizeof(zms[0]);
	for (int i = 0; i < zCount; i++) {

		if (zms[i].dead == true) {
			continue;
		}

		int  row = zms[i].row;
		for (int j = 0; j < 9; j++) {
			if (map[row][j].type == 0) {
				continue;//找到有植物的列
			}

			else {
				int x = 256 + j * 81;
				int x1 = x + 10;
				int x2 = x + 60;
				int x3 = zms[i].x;
				if (x3 > x1 && x3 < x2) {
					//尝试修改多奶龙攻击问题
					//if (zms[i].eating == true) {
					//	map[row][j].deadTimer ++;
					//	if (map[row][j].deadTimer > map[row][j].blood) {
					//		map[row][j].deadTimer = 0;
					//		map[row][j].type = 0;
					//		//死亡后让所有正在攻击的奶龙恢复行走
					//		//为什么多个奶龙同时被恢复仅有一个能行走？？？？？？
					//		while (map[row][j].catchs != 0) {
					//			zms[map[row][j].catcher[map[row][j].catchs]].eating = false;
					//			zms[map[row][j].catcher[map[row][j].catchs]].frameIndex = 0;
					//			zms[map[row][j].catcher[map[row][j].catchs]].speed = 1;
					//			map[row][j].catcher[map[row][j].catchs-1] = 0;
					//			map[row][j].catchs -= 1;
					//		}
					//		continue;
					//	}
					//}


					//if(zms[i].eating == false) {
					//	map[row][j].catchs += 1;//记录被几个奶龙攻击
					//	map[row][j].catcher[map[row][j].catchs] = i;//记录第i个奶龙的下标
					//	zms[i].eating = true;
					//	zms[i].speed = 0;
					//	zms[i].frameIndex = 0;
					//}
					
					if (map[row][j].catched) {
						map[row][j].deadTimer++;
						if (map[row][j].deadTimer > map[row][j].blood){
							map[row][j].deadTimer = 0;
							map[row][j].type = 0;
							zms[i].eating = false;
							zms[i].frameIndex = 0;
							zms[i].speed = 1;
						}
					}
					else {
						map[row][j].catched = true;
						map[row][j].deadTimer = 0;
						zms[i].eating = true;
						zms[i].speed = 0;
						zms[i].frameIndex = 0;
					}
				}
			}



		}
	}
}


//碰撞检测
void collisionCheck() {
	checkBulletZm();//子弹对僵尸的碰撞检测
	checkZMZhiWu();//僵尸对植物的碰撞检测
}

//更新橙子普通子弹位置
void updateOrgBulletNormal() {
	int bulletMax = sizeof(orgbullet) / sizeof(orgbullet[0]);
	for (int i = 0; i < bulletMax; i++) {
		if (orgbullet[i].used == true) {
			orgbullet[i].x += orgbullet[i].speed;
			if (orgbullet[i].x>= wid) {
				orgbullet[i].used = false;
			}
			if (orgbullet[i].blast == true) {
				orgbullet[i].frameIndex++;
				if (orgbullet[i].frameIndex >= 4) {
					orgbullet[i].blast = false;
					orgbullet[i].used = false;
				}
			}
		}
	}
}

//图片渲染
void updateiner()
{
	xway = 0;
	putimage(xway, 0, &bg);//展现背景图
	putimagePNG(200, 0, &tool);//展现植物栏

	for (int i = 0; i < zhiwucount; i++)//展现植物卡牌
	{
		int x = 270 + 63 * i;
		int y = 2;
		putimagePNG(x, y, &card[i]);
	}


	//挨个判断格子里是否有植物，为了让植物动起来
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			if (map[i][j].type > 0)
			{
				int zhiwutype = map[i][j].type - 1;//植物编号导入zhiwutype
				int index = map[i][j].frameindex;//帧数导入Index
				if (zhiwutype != 2) {
					putimagePNG(map[i][j].x, map[i][j].y, zhiwu[zhiwutype][index]);//展现植物的下一帧
				}
				else {
					if (map[i][j].status == 0) {
						putimagePNG(map[i][j].x, map[i][j].y, zhiwu[zhiwutype][index]);
					}
					else {
						putimagePNG(map[i][j].x, map[i][j].y, zhiwu[zhiwutype+1][index]);
					}
				}
			}
		}
	}



	//展现阳光下降和停在草地上
	int ballmax = sizeof(balls) / sizeof(balls[0]);
	for (int i = 0; i < ballmax; i++)
	{
		if (balls[i].used == true || balls[i].xoff != 0)
		{

			putimagePNG(balls[i].pCur.x, balls[i].pCur.y, &imgtaotao);
		}

	}

	//输出阳光值
	char scoreText[8];
	sprintf_s(scoreText, sizeof(scoreText), "%d", Sunshine);
	outtextxy(216, 60, scoreText);


	//绘制僵尸
	int zmmax = sizeof(zms) / sizeof(zms[0]);
	for (int i = 0; i < zmmax; i++) {
		if (zms[i].used) {
			//IMAGE *img = &ZM[zms[i].frameIndex];
			//IMAGE* img = (zms[i].dead) ? ZMdead : ZM;
			IMAGE* img = NULL;
			if (zms[i].dead)
				img = ZMdead;
			else if (zms[i].eating == true && zms[i].dead == false)
				img = ZMeat;
			else img = ZM;

			img += zms[i].frameIndex;

			putimagePNG(zms[i].x, zms[i].y - img->getheight(), img);


		}
	}

	//绘制橙子普通子弹
	int bulletMax = sizeof(orgbullet) / sizeof(orgbullet[0]);
	for (int i = 0; i < bulletMax; i++) {
		if (orgbullet[i].used == true) {
			if (orgbullet[i].blast == true) {
				IMAGE* img = &imageOrgBulletNormalBlast[orgbullet[i].frameIndex];
				putimagePNG(orgbullet[i].x, orgbullet[i].y, img);
			}
			else {
				putimagePNG(orgbullet[i].x, orgbullet[i].y, &imageOrgBulletNormal);
			}
		}
	}

	if (icard > 0)
	{

		putimagePNG(nowx - 30, nowy - 42, zhiwu[icard - 1][0]);//展现植物跟随鼠标移动的图片
	}
}

//更新
void update()
{
	BeginBatchDraw();//双缓冲开始

	updateiner();

	EndBatchDraw();//双缓冲结束
}

//创建开始界面
void startUI()
{
	IMAGE imgbg1,loadin1,loadin2;
	loadimage(&imgbg1, "res/bg1.jpg");
	loadimage(&loadin1, "res/loadin1.png");
	loadimage(&loadin2, "res/loadin2.png");
	int tag = 0;

	while (1)
	{
		BeginBatchDraw();
		putimage(0, 0, &imgbg1);
		putimagePNG(285, 215,tag ? &loadin2 : &loadin1);

		ExMessage msg;
		if (peekmessage(&msg))//判断鼠标是否在点开始游戏的选项
		{
			if (msg.x > 450 && msg.y > 230 && msg.x < 720 && msg.y < 275)
			{
				tag = 1;
				

			}
			else if (msg.message==WM_LBUTTONDOWN&&msg.x>450&&msg.y>230&&msg.x<720&&msg.y<275)
			{
				tag = 1;
				
				
			}
			else if (msg.x < 450 || msg.y < 230 || msg.x > 720 || msg.y > 275)
			{
				tag = 0;

			}
			else if (msg.message == WM_LBUTTONUP && (msg.x < 450 || msg.y < 230 || msg.x > 720 || msg.y > 275))
			{
				tag = 0;
				
			}
			if (msg.message == WM_LBUTTONUP && msg.x > 450 && msg.y > 230 && msg.x < 720 && msg.y < 275)
			{
				gamerun = 1;
				EndBatchDraw();
				break;
			}
		}
		EndBatchDraw();
	}

}

//片头转场
void View()

{
	int xMin = wid - bg.getwidth();
	vector2 loc[9] = {
		{450,80} ,{430,160},{530,170},{430,200},{415,270},{465,370},{505,340},{605,280},{590,340}
	};

	int index[9];
	for (int i = 0; i < 9; i++) {
		index[i] = rand() % 8;
	}

	int count = 0;
	for (int x = 0; x >= xMin; x -= 2) {
		BeginBatchDraw();
		putimage(x, 0, &bg);

		count++;
		for (int k = 0; k < 9; k++) {
			putimagePNG(loc[k].x - xMin + x, loc[k].y, &ZMstand[index[k]]);
			if (count >= 3) {
				index[k] = (index[k] + 1) % 8;
			}
		}
		if (count >= 3)count = 0;
		EndBatchDraw();
		Sleep(5);
	}


	for (int i = 0; i < 10; i++) {
		BeginBatchDraw();

		putimage(xMin, 0, &bg);
		for (int k = 0; k < 9; k++) {
			putimagePNG(loc[k].x, loc[k].y, &ZMstand[index[k]]);
			index[k] = (index[k] + 1) % 8;
		}
		EndBatchDraw();
		Sleep(90);
	}


	for (int x = xMin; x <= 0; x += 2) {
		BeginBatchDraw();
		putimage(x, 0, &bg);

		count++;
		for (int k = 0; k < 9; k++) {
			putimagePNG(loc[k].x - xMin + x, loc[k].y, &ZMstand[index[k]]);
			if (count >= 3) {
				index[k] = (index[k] + 1) % 8;
			}
		}
		if (count >= 3)count = 0;
		EndBatchDraw();
		Sleep(5);
	}


}

//片头动画剧情
void startUIsyx()
{
	IMAGE syx;
	IMAGE word[4][10];
	IMAGE bg;

	ExMessage msg;

	loadimage(&syx, "res/head.png");
	loadimage(&bg, "res/bg.png");
	
		loadimage(&word[0][9], "res/startUI/1.png");
	
	for (int i = 0; i < 9; i++) {
		float k = (i + 1) * 0.1 + 0.2;
		loadimage(&word[0][i], "res/startUI/1.png", word[0][9].getwidth() * k, word[0][9].getheight() * k, true);
	}
	for (int i = 0; i < 9; i++) {
		float k = (i + 1) * 0.1 + 0.2;
		loadimage(&word[1][i], "res/startUI/2.png", word[0][9].getwidth() * k, word[0][9].getheight() * k, true);
	}
	for (int i = 0; i < 9; i++) {
		float k = (i + 1) * 0.1 + 0.2;
		loadimage(&word[2][i], "res/startUI/3.png", word[0][9].getwidth() * k, word[0][9].getheight() * k, true);
	}
	for (int i = 0; i < 9; i++) {
		float k = (i + 1) * 0.1 + 0.2;
		loadimage(&word[3][i], "res/startUI/4.png", word[0][9].getwidth() * k, word[0][9].getheight() * k, true);
	}
	
	
	for (int z = 0; z < 9; z++)
	{
		BeginBatchDraw();

		putimagePNG(0, 0, &bg);
		putimagePNG(0, 0, &syx);
		putimagePNG(500, 350, &word[0][z]);

		EndBatchDraw();
		Sleep(40);
	}
	Sleep(3000);
	BeginBatchDraw();

	putimagePNG(0, 0, &bg);
	putimagePNG(0, 0, &syx);
	putimagePNG(500, 350, &word[1][8]);

	EndBatchDraw();
	Sleep(3000);
	for (int z = 7; z >=0; z--)
	{
		BeginBatchDraw();

		putimagePNG(0, 0, &bg);
		putimagePNG(0, 0, &syx);
		putimagePNG(500, 350, &word[1][z]);

		EndBatchDraw();
		Sleep(40);
	}
	

	View();//转场

	for (int z = 0; z < 9; z++)
	{
		BeginBatchDraw();

		putimagePNG(0, 0, &bg);
		putimagePNG(0, 0, &syx);
		putimagePNG(500, 350, &word[2][z]);

		EndBatchDraw();
		Sleep(40);
	}
	Sleep(3000);

	for (int z = 0; z < 9; z++)
	{
		BeginBatchDraw();

		putimagePNG(0, 0, &bg);
		putimagePNG(0, 0, &syx);
		putimagePNG(500, 350, &word[3][z]);

		EndBatchDraw();
		Sleep(40);
	}
	Sleep(3000);






}


//工具栏下落
void tooldown() {
	int height = tool.getheight();
	for (int y = -height;y <= 0;y++) {
		BeginBatchDraw();
		putimagePNG(0, 0, &bg);
		putimagePNG(200, y, &tool);

		for (int i = 0; i < zhiwucount; i++)//展现植物卡牌
		{
			int x = 270 + 63 * i;
			int t = 2 + y;
			putimagePNG(x, t, &card[i]);
		}

		EndBatchDraw();
		Sleep(3);
	}

}

//失败动画
void loseUI()
{
	IMAGE syx;
	IMAGE word[10];
	loadimage(&syx, "res/head.png");
	loadimage(&word[9], "res/endUI/fail.png");
	for (int i = 0; i < 9; i++) {
		float k = (i + 1) * 0.1+0.2;
		loadimage(&word[i], "res/endUI/fail.png", word[9].getwidth() * k,word[9].getheight() * k, true);
	}
	
	for (int z = 0; z < 9; z++)
	{
		BeginBatchDraw();

		updateiner();
		putimagePNG(0, 0, &syx);
		putimagePNG(500, 350, &word[z]);
		


		EndBatchDraw();
		Sleep(40);
	}
	

}


//胜利动画
void winUI()
{
	IMAGE syx;
	IMAGE word[10];
	loadimage(&syx, "res/head.png");
	loadimage(&word[9], "res/endUI/win.png");
	for (int i = 0; i < 9; i++) {
		float k = (i + 1) * 0.1 + 0.2;
		loadimage(&word[i], "res/endUI/win.png", word[9].getwidth() * k, word[9].getheight() * k, true);
	}

	for (int z = 0; z < 9; z++)
	{
		BeginBatchDraw();

		updateiner();
		putimagePNG(0, 0, &syx);
		putimagePNG(500, 350, &word[z]);



		EndBatchDraw();
		Sleep(40);
	}


}

//结束判断
bool check() {
	int m = false;
	if (gamestatus == Win) {
		Sleep(2000);
		//loadimage(0, "res/");
		m = true;
	}
	else if (gamestatus == Lose) {
		Sleep(2000);
		//loadimage(0, "res/");
		m = true;
	}
	return m;
}

//结束动画
void endjudge()
{
	if (gamestatus == Win)
	{
		winUI();

	}
	else
	{

		loseUI();
	}
}

//重新开始
int again()
{
	IMAGE again1,again2;
	int tag=0;
	loadimage(&again1, "res/again1.png");
	loadimage(&again2, "res/again2.png");
	while (1)
	{
		BeginBatchDraw();
		
		putimagePNG(550, 200, tag ? &again2 : &again1);

		ExMessage msg;
		if (peekmessage(&msg))//判断鼠标是否在点开始游戏的选项
		{
			if (msg.x > 550 && msg.y > 200 && msg.x < 850 && msg.y < 400)
			{
				tag = 1;


			}
			else if (msg.message == WM_LBUTTONDOWN && msg.x > 550 && msg.y > 200 && msg.x < 850 && msg.y < 400)
			{
				tag = 1;


			}
			else if (msg.x < 550 || msg.y < 200 || msg.x > 850 || msg.y > 400)
			{
				tag = 0;

			}
			else if (msg.message == WM_LBUTTONUP && (msg.x < 550 || msg.y < 200 || msg.x > 850 || msg.y > 400))
			{
				tag = 0;


			}
			if (msg.message == WM_LBUTTONUP && msg.x > 550 && msg.y > 200 && msg.x < 850 && msg.y < 400)
			{
				
				EndBatchDraw();
				return 1;
				break;
			}
		}
		EndBatchDraw();
	}






}


int main(void)
{


	start:
	gameinit();//初始化
	startUI();//先展现开始界面
	startUIsyx();//片头剧情
	tooldown();//工具栏下落
	int timer = 0;
	bool flag = true;

	while(1)
	{
		userclick();//用户输入
		timer += getDelay();
		if (timer > 20)//计时器
		{
			flag = true;
			timer = 0; 
		}

		if (flag)
		{
			createZM();//生成僵尸
			updateZM();//更新僵尸状态，即让僵尸动起来
			shootOrgBulletNormal();//发射橙子普通子弹
			pounchcheck();//实现枫叶攻击
			collisionCheck();//实现子弹和僵尸的碰撞检测
			updateOrgBulletNormal();//更新橙子普通子弹位置
			updatezhiwu();//换植物帧
			flag = false;
		}
		update();//渲染
		gamerun = 0;
		if (check()) {
			gamerun = 1;
			break;
		}
		
	} 
	endjudge();

	while (1)
	{
		if (again() == 1)
		{
			goto start;
			break;
		}

	}
	system("pause");
	return 0;
}