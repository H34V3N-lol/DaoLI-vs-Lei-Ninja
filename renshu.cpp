#include <easyx.h>
#include <iostream>
#include <graphics.h>
#include <Windows.h>
#include <mmsystem.h>
#include <time.h>
#include <string>
using namespace std;
#pragma comment(lib,"winmm.lib")
//创建一个gameover变量，用于确认游戏是否结束
bool gameOver = false;
//先创建一个共有基类 写入共有的属性 在基类里写上两个玩家操作的共有属性，如移动 和血量相关的内容
class player {
public:
    bool juese = true;
    int hp;
    int ap;
    int atkSpeed = 0;
    bool atkIfUp = true;
    int upSpeed;
    int g = 10;
    int atk = 5;
    int a_speed = 0;
    int apreoverSpeed = 1;
    int upZeroSpeed = 0;
    int hurtCoolDown = 0;
    int medicine = 3;
    int strengthernCount = 0;
    int moveCoolDown = 0;
    int jianqi = 0;
    bool atkPosition = true;
    int medicTime = 0;
    //int juese = 1;//角色属性，不同的角色对应不同的技能演出 1是蕾忍 2是道理
    bool position = true; //布尔值确定左右方向，默认true是向右
public:

    player(){
        hp = 100;
        ap = 100;
        upSpeed = 0;
    }
};

//设置玩家具体的类
class player1 : public player {
public:
    int x_position = 0;
    int y_position = 0;   //x轴的范围：0 - 720 y轴的范围： 0 - 320

public:
    //移动
    

    void upMove() {
        upSpeed = 20;
    }


    //检查玩家当前血量
    void checkhp() {
        if (hp <= 0) {
            gameOver = true;
        }
    }
    void hurt() {
        hurtCoolDown = 30;
    }


    //实现玩家的攻击
    void attack(player1 &player22) {
        if (atkSpeed != 0 || hurtCoolDown != 0 ) return;
        int x1 = x_position;
        int x2 = player22.x_position;
        int y1 = y_position;
        int y2 = player22.y_position;
        atkSpeed = 40;
        if (((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) <= 25600) {
            if (position == true && x1 <= x2) {
                player22.hp -= atk;
                if (strengthernCount != 0) {
                    strengthernCount -= 1;
                    player22.hp -= 10;
                }
                player22.hurt();
                player22.checkhp();
            }
            else if (position == false && x1 >= x2) {
                player22.hp -= atk;
                if (strengthernCount != 0) {
                    strengthernCount -= 1;
                    player22.hp -= 10;
                }
                player22.hurt();
                player22.checkhp();
            }
        }
        else {
            jianqi = 40;
            atkPosition = position;
        }
    }
    //攻击造成的硬直
    
 
    //技能：强化自己的攻击
    void Strengthen() {
        if (ap >= 90 && hurtCoolDown == 0) {
            moveCoolDown = 40;
            strengthernCount = 3;
            ap -= 90;
            if (juese == true) {
                cout<<PlaySound("soundSourse/leirenStrengththen.wav", NULL, SND_FILENAME | SND_ASYNC);
            }
            else {
                cout<<PlaySound("soundSourse/daoliStrengthen.wav", NULL, SND_FILENAME | SND_ASYNC);
            }
        }

    }

    //技能：回血,消耗AP和回血次数

    void haveMedicine() {
        if (ap >= 70 && medicine != 0) {
            ap -= 70;
            hp += 20;
            medicine -= 1;
            if (hp > 100)hp = 100;
            medicTime = 50;
            if (juese == true) {
                PlaySound("soundSourse/leirenMedicine.wav", NULL, SND_FILENAME|SND_ASYNC);
            }
            else {
                PlaySound("soundSourse/daoliMedicine.wav", NULL, SND_FILENAME | SND_ASYNC);
            }

                
        }

    }
};

//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================

//接下来定义一些和按钮有关的函数
ExMessage input1 = { 0 };
bool ifinarea(int mx, int my, int x, int y, int h, int w) {
    if (mx > x && mx < x + w && my > y && mx < y + h) {
        return true;
    }
}

bool button(int x,int y,int h,int w,const char* text){
    fillroundrect(x, y, x + w, y + h, 5, 5);
    outtextxy(x, y, _T(text));
    if (input1.message == WM_LBUTTONDOWN && ifinarea(input1.x, input1.y, x, y, h, w))
        return true;
}

//设置一个函数，在主函数运行时，先运行这个函数，实现游戏开始前的主窗口
void mainwindow() {
    initgraph(800, 400, EX_SHOWCONSOLE);
    setbkcolor(WHITE);
    cleardevice();
    settextcolor(BLACK);
    settextstyle(40, 0,_T("微软雅黑"));
    setbkmode(TRANSPARENT);
    outtextxy(260, 0, _T("吓我一跳我释放忍术"));
    bool gamestart = false;
    IMAGE jianwei;
    loadimage(&jianwei, "jianwei.png", 698, 154);
    putimage(10, 200, &jianwei);
    while (true) {
        BeginBatchDraw();
        if (peekmessage(&input1, EX_MOUSE)) {}
        if (button(250, 120, 35, 150, "点击任意处开始游戏")) {
            gamestart = true;
            closegraph();
            input1.message = 0;
            break;
        }
        
        EndBatchDraw();
    } 
    
}
clock_t myFPS = 1000 / 180;
int starttime = 0;
int frametime = 0;
//定义设置图的全局函数 避免图像重叠时发生互相异或
void putImagie(player1 myPlayer,IMAGE tu,IMAGE black) {
    putimage(myPlayer.x_position, myPlayer.y_position, &tu, NOTSRCERASE);
    putimage(myPlayer.x_position, myPlayer.y_position, &black, SRCINVERT);
}

    //先把大致框架写成这样，接下来先捣鼓可视化界面和移动问题
ExMessage input = { 0 };

//主函数======================================================================================================================
int main()
{   
    while (true) {
        mainwindow();
        player1 a_player1;
        player1 a_player2;
        a_player2.juese = false;
        a_player1.x_position = 0;
        a_player1.y_position = 320;
        a_player2.x_position = 720;
        a_player2.y_position = 320;
        string tmpstr;
        initgraph(800, 400, EX_SHOWCONSOLE);
        IMAGE player1right;
        IMAGE player2left;
        loadimage(&player1right, "leiren.png", 80, 80);
        loadimage(&player2left, "daoli.png", 80, 80);
        IMAGE cunzhuang;
        IMAGE fireCunzhuang;
        loadimage(&cunzhuang, "cunzhuang.png", 800, 400);
        loadimage(&fireCunzhuang, "firecunzhuang.png", 800, 400);
        //做一个透明的贴图
        IMAGE leirenBlackright;
        IMAGE daoliBlackleft;
        IMAGE leirenleft;
        IMAGE leirenBlackleft;
        IMAGE leirenHurtRight;
        IMAGE leirenHurtLeft;
        IMAGE ranshaodao;
        IMAGE ranshaodaoBlack;
        loadimage(&ranshaodao, "ranshaodao.png", 80, 80);
        loadimage(&ranshaodaoBlack, "ranshaodaoblack.png", 80, 80);
        loadimage(&leirenHurtRight, "leirenHurtRight.png", 80, 80);
        loadimage(&leirenHurtLeft, "leirenHurtLeft.png", 80, 80);
        loadimage(&leirenleft, "leirenleft.png", 80, 80);
        loadimage(&leirenBlackleft, "leirenblackleft.png", 80, 80);
        IMAGE wowoshou;
        IMAGE wowoshouBlack;
        IMAGE wowoshuangshou;
        IMAGE wowoshuangshouBlack;
        loadimage(&wowoshou, "wowoshou.png", 80, 80);
        loadimage(&wowoshouBlack, "wowoshouBlack.png", 80, 80);
        loadimage(&wowoshuangshou, "wowoshuangshou.png", 80, 80);
        loadimage(&wowoshuangshouBlack, "wowoshuangshouBlack.png", 80, 80);
        IMAGE daoliright;
        IMAGE daoliblackright;
        IMAGE daoliBlackLeft;
        IMAGE daoliHurtLeft;
        IMAGE daoliHurtRight;
        IMAGE lizitou;
        IMAGE lizitouBlack;
        loadimage(&lizitou, "lizitou.png", 90, 90);
        loadimage(&lizitouBlack, "lizitouBlack.png", 90, 90);
        loadimage(&daoliHurtLeft, "daoliHurtLeft.png", 80, 80);
        loadimage(&daoliHurtRight, "daoliHurtRight.png", 80, 80);
        loadimage(&daoliBlackLeft, "daoliBlack.png", 80, 80);
        loadimage(&daoliright, "daoliright.png", 80, 80);
        loadimage(&daoliblackright, "daoliblackright.png", 80, 80);
        loadimage(&leirenBlackright, "leirenBlack.png", 80, 80);
        loadimage(&daoliBlackleft, "daoliBlack.png", 80, 80);
        IMAGE jiucaiheziSmall;
        IMAGE jiucaiheziSmallBlack;
        loadimage(&jiucaiheziSmall, "jiucaihezi.png", 20, 20);
        loadimage(&jiucaiheziSmallBlack, "jiucaiheziblack.png", 20, 20);
        IMAGE xiangpiaopiao;
        IMAGE xiangpiaopiaoBlack;
        loadimage(&xiangpiaopiao, "xiangpiaopiao.png", 80, 80);
        loadimage(&xiangpiaopiaoBlack, "xiangpiaopiaoBlack.png", 80, 80);
        IMAGE jiucaihezi;
        IMAGE jiucaiheziBlack;
        loadimage(&jiucaihezi, "jiucaihezi.png", 80, 80);
        loadimage(&jiucaiheziBlack, "jiucaiheziBlack.png", 80, 80);
        IMAGE xiangpiaopiaoSmall;
        IMAGE xiangpiaopiaoSmallBlack;
        loadimage(&xiangpiaopiaoSmall, "xiangpiaopiao.png", 20, 20);
        loadimage(&xiangpiaopiaoSmallBlack, "xiangpiaopiaoBlack.png", 20, 20);
        //攻击动画
        IMAGE atkLeft[10];
        IMAGE atkRight[10];
        loadimage(&atkRight[0], "atk1.png", 80, 80);
        loadimage(&atkRight[1], "atk2.png", 80, 80);
        loadimage(&atkRight[2], "atk3.png", 80, 80);
        loadimage(&atkRight[3], "atk4.png", 80, 80);
        loadimage(&atkRight[4], "atk5.png", 80, 80);
        loadimage(&atkRight[5], "atk1Black.png", 80, 80);
        loadimage(&atkRight[6], "atk2Black.png", 80, 80);
        loadimage(&atkRight[7], "atk3Black.png", 80, 80);
        loadimage(&atkRight[8], "atk4Black.png", 80, 80);
        loadimage(&atkRight[9], "atk5Black.png", 80, 80);
        loadimage(&atkLeft[0], "atk11.png", 80, 80);
        loadimage(&atkLeft[1], "atk22.png", 80, 80);
        loadimage(&atkLeft[2], "atk33.png", 80, 80);
        loadimage(&atkLeft[3], "atk44.png", 80, 80);
        loadimage(&atkLeft[4], "atk55.png", 80, 80);
        loadimage(&atkLeft[5], "atk11Black.png", 80, 80);
        loadimage(&atkLeft[6], "atk22Black.png", 80, 80);
        loadimage(&atkLeft[7], "atk33Black.png", 80, 80);
        loadimage(&atkLeft[8], "atk44Black.png", 80, 80);
        loadimage(&atkLeft[9], "atk55Black.png", 80, 80);
        IMAGE lizitouHurt;
        loadimage(&lizitouHurt, "lizitouHurt.png", 90, 90);
        //接下来处理游戏开始的部分
        int y = 320;
        int x1 = 0;
        int x2 = 720;
        int panduan = 0;
        int wowoshoutick = 400;
        int dabiantick = 400;
        while (true) {
            cleardevice();
            BeginBatchDraw();
            setbkcolor(WHITE);
            starttime = clock();
            if (x1 != 280 && panduan == 0) {
                x1+= 10;
                x2-= 10;
            }
            else if (panduan == 0) {
                panduan = 1;
                PlaySound("soundSourse/wowoshou.wav", NULL, SND_FILENAME | SND_ASYNC);
            }

            if (panduan == 1 && wowoshoutick != 0) {
                wowoshoutick -= 1;
                if (wowoshoutick >= 201) {
                    putimage(361, y, &wowoshouBlack, NOTSRCERASE);
                    putimage(361, y, &wowoshou, SRCINVERT);
                }
                else if (wowoshoutick == 200) {
                    PlaySound("soundSourse/wowoshuangshou.wav", NULL, SND_FILENAME | SND_ASYNC);
                }
                else if (wowoshoutick > 0) {
                    putimage(361, y, &wowoshuangshouBlack, NOTSRCERASE);
                    putimage(361, y, &wowoshuangshou, SRCINVERT);
                }
            }
            else if (panduan == 1) {
                panduan = 2;
            }

            if (panduan == 2 && dabiantick != 0) {
                dabiantick--;
                if (dabiantick == 390) PlaySound("soundSourse/leirenlose.wav", NULL, SND_FILENAME | SND_ASYNC);
                if (dabiantick == 200) {
                    
                    PlaySound("soundSourse/oneideshou.wav", NULL, SND_FILENAME | SND_ASYNC);

                }
            }
            else if (panduan == 2) {
                PlaySound("soundSourse/shifangrenshu.wav", NULL, SND_FILENAME | SND_ASYNC);
                panduan++;
            }
            if (panduan == 3 && x1 != 0) {
                x1 -= 2;
                x2 += 2;
            }
            else if (panduan == 3) panduan++;
            else if (panduan == 4)break;
            
            if (panduan <= 1) {
           
                putimage(x1, y, &leirenBlackright, NOTSRCERASE);
                putimage(x1, y, &player1right, SRCINVERT);
                putimage(x2, y, &leirenBlackleft, NOTSRCERASE);
                putimage(x2, y, &leirenleft, SRCINVERT);
                
            }
            else if (panduan == 2 && dabiantick >= 201) {

                putimage(x1, y, &leirenBlackright, NOTSRCERASE);
                putimage(x1, y, &player1right, SRCINVERT);
                putimage(x2, y, &leirenBlackleft, NOTSRCERASE);
                putimage(x2, y, &leirenHurtLeft, SRCINVERT);
                
            }
            else {
                putimage(x1, y, &leirenBlackright, NOTSRCERASE);
                putimage(x1, y, &player1right, SRCINVERT);
                putimage(x2, y, &daoliBlackleft, NOTSRCERASE);
                putimage(x2, y, &player2left, SRCINVERT);
                
            }
            EndBatchDraw();
            frametime = clock() - starttime;
            if (frametime < myFPS) {
                Sleep(myFPS - frametime);
            }
            
            
        }

        gameOver = false;
        while (true) {
            //基础设置
            starttime = clock();
            setbkcolor(WHITE);


            //更新玩家1的位置信息
            BeginBatchDraw();
            //平移
            if (a_player1.hurtCoolDown != 0 || a_player1.moveCoolDown != 0) {
                if (a_player1.hurtCoolDown != 0) a_player1.hurtCoolDown -= 1;
                if (a_player1.moveCoolDown != 0) a_player1.moveCoolDown -= 1;
            }
            else {
                if (a_player1.x_position != 0 and a_player1.x_position != 720) a_player1.x_position += a_player1.a_speed;
                else if (a_player1.x_position != 0 and a_player1.a_speed <= 0) a_player1.x_position += a_player1.a_speed;
                else if (a_player1.x_position != 720 and a_player1.a_speed >= 0) a_player1.x_position += a_player1.a_speed;
            }
            //跳跃
            a_player1.y_position -= a_player1.upSpeed;
            if (a_player1.upZeroSpeed != 0) {
                a_player1.upSpeed -= 1;
                if (a_player1.upSpeed == a_player1.upZeroSpeed) {
                    a_player1.upSpeed = 0;
                    a_player1.upZeroSpeed = 0;
                }
            }

            //更新玩家1的状态信息
            if (a_player1.ap < 100) a_player1.ap += a_player1.apreoverSpeed;
            if (a_player1.atkSpeed != 0)a_player1.atkSpeed -= 1;
            //更新玩家2的位置信息
                //移动
            if (a_player2.hurtCoolDown != 0 || a_player2.moveCoolDown != 0) {
                if (a_player2.hurtCoolDown != 0) a_player2.hurtCoolDown -= 1;
                if (a_player2.moveCoolDown != 0) a_player2.moveCoolDown -= 1;
            }
            else {
                if (a_player2.x_position != 0 and a_player2.x_position != 720)a_player2.x_position += a_player2.a_speed;
                else if (a_player2.x_position != 0 and a_player2.a_speed <= 0)a_player2.x_position += a_player2.a_speed;
                else if (a_player2.x_position != 720 and a_player2.a_speed >= 0)a_player2.x_position += a_player2.a_speed;
            }
            //跳跃
            a_player2.y_position -= a_player2.upSpeed;
            if (a_player2.upZeroSpeed != 0) {
                a_player2.upSpeed -= 1;
                if (a_player2.upSpeed == a_player2.upZeroSpeed) {
                    a_player2.upSpeed = 0;
                    a_player2.upZeroSpeed = 0;
                }
            }

            //更新玩家1的状态信息
            if (a_player2.ap < 100) a_player2.ap += a_player2.apreoverSpeed;
            if (a_player2.atkSpeed != 0)a_player2.atkSpeed -= 1;

            //图像部分更新区=============================================================================================================
            cleardevice();
            //玩家12的位置信息
            if (a_player1.hurtCoolDown != 0) {
                if (a_player1.position == true) {
                    putimage(a_player1.x_position, a_player1.y_position, &leirenBlackright, NOTSRCERASE);
                    putimage(a_player1.x_position, a_player1.y_position, &leirenHurtRight, SRCINVERT);
                }
                else {
                    putimage(a_player1.x_position, a_player1.y_position, &leirenBlackleft, NOTSRCERASE);
                    putimage(a_player1.x_position, a_player1.y_position, &leirenHurtLeft, SRCINVERT);
                }
            }
            else {
                if (a_player1.position == true) {
                    putimage(a_player1.x_position, a_player1.y_position, &leirenBlackright, NOTSRCERASE);
                    putimage(a_player1.x_position, a_player1.y_position, &player1right, SRCINVERT);
                }
                else {
                    putimage(a_player1.x_position, a_player1.y_position, &leirenBlackleft, NOTSRCERASE);
                    putimage(a_player1.x_position, a_player1.y_position, &leirenleft, SRCINVERT);
                }
            }
            //特殊状态：攻击强化的贴图
            if (a_player1.strengthernCount != 0) {
                putimage(a_player1.x_position + 40, a_player1.y_position, &ranshaodaoBlack, NOTSRCERASE);
                putimage(a_player1.x_position + 40, a_player1.y_position, &ranshaodao, SRCINVERT);
            }
            //未命中的贴图

            if (a_player1.jianqi != 0) {
                a_player1.jianqi -= 1;
                if (a_player1.atkPosition == true) {
                    if (a_player1.jianqi / 8 == 4) {
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[5], NOTSRCERASE);
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[0], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 3) {
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[6], NOTSRCERASE);
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[1], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 2) {
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[7], NOTSRCERASE);
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[2], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 1) {
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[8], NOTSRCERASE);
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[3], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 0) {
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[9], NOTSRCERASE);
                        putimage(a_player1.x_position + 80, a_player1.y_position, &atkRight[4], SRCINVERT);
                    }
                }
                else {
                    if (a_player1.jianqi / 8 == 4) {
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[5], NOTSRCERASE);
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[0], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 3) {
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[6], NOTSRCERASE);
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[1], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 2) {
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[7], NOTSRCERASE);
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[2], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 1) {
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[8], NOTSRCERASE);
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[3], SRCINVERT);
                    }

                    if (a_player1.jianqi / 8 == 0) {
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[9], NOTSRCERASE);
                        putimage(a_player1.x_position - 80, a_player1.y_position, &atkLeft[4], SRCINVERT);
                    }
                }


            }

            if (a_player2.jianqi != 0) {
                a_player2.jianqi -= 1;
                if (a_player2.atkPosition == true) {
                    if (a_player2.jianqi / 8 == 4) {
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[5], NOTSRCERASE);
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[0], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 3) {
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[6], NOTSRCERASE);
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[1], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 2) {
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[7], NOTSRCERASE);
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[2], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 1) {
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[8], NOTSRCERASE);
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[3], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 0) {
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[9], NOTSRCERASE);
                        putimage(a_player2.x_position + 80, a_player2.y_position, &atkRight[4], SRCINVERT);
                    }
                }
                else {
                    if (a_player2.jianqi / 8 == 4) {
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[5], NOTSRCERASE);
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[0], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 3) {
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[6], NOTSRCERASE);
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[1], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 2) {
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[7], NOTSRCERASE);
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[2], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 1) {
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[8], NOTSRCERASE);
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[3], SRCINVERT);
                    }

                    if (a_player2.jianqi / 8 == 0) {
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[9], NOTSRCERASE);
                        putimage(a_player2.x_position - 80, a_player2.y_position, &atkLeft[4], SRCINVERT);
                    }
                }


            }
            if (a_player2.strengthernCount != 0) {}

            else if (a_player2.hurtCoolDown != 0) {
                if (a_player2.position == true) {
                    putimage(a_player2.x_position, a_player2.y_position, &daoliblackright, NOTSRCERASE);
                    putimage(a_player2.x_position, a_player2.y_position, &daoliHurtRight, SRCINVERT);
                }
                else {
                    putimage(a_player2.x_position, a_player2.y_position, &daoliBlackLeft, NOTSRCERASE);
                    putimage(a_player2.x_position, a_player2.y_position, &daoliHurtLeft, SRCINVERT);

                }
            }
            else {
                if (a_player2.position == true) {
                    putimage(a_player2.x_position, a_player2.y_position, &daoliblackright, NOTSRCERASE);
                    putimage(a_player2.x_position, a_player2.y_position, &daoliright, SRCINVERT);
                }
                else {
                    putimage(a_player2.x_position, a_player2.y_position, &daoliBlackLeft, NOTSRCERASE);
                    putimage(a_player2.x_position, a_player2.y_position, &player2left, SRCINVERT);
                }
            }

            //玩家2攻击强化的贴图
            if (a_player2.strengthernCount != 0) {
                if(a_player2.hurtCoolDown == 0){
                    putimage(a_player2.x_position, a_player2.y_position, &lizitouBlack, NOTSRCERASE);
                    putimage(a_player2.x_position, a_player2.y_position, &lizitou, SRCINVERT);
                }
                else {
                    putimage(a_player2.x_position, a_player2.y_position, &lizitouBlack, NOTSRCERASE);
                    putimage(a_player2.x_position, a_player2.y_position, &lizitouHurt, SRCINVERT);
                }
            }
            settextcolor(BLACK);


            //玩家1回血技能的贴图
            if (a_player1.medicTime > 0) {
                a_player1.medicTime -= 1;
                putimage(a_player1.x_position, a_player1.y_position - 80, &xiangpiaopiaoBlack, NOTSRCERASE);
                putimage(a_player1.x_position, a_player1.y_position - 80, &xiangpiaopiao, SRCINVERT);
            }

            //玩家2回血技能的贴图
            if (a_player2.medicTime > 0) {
                a_player2.medicTime -= 1;
                putimage(a_player2.x_position, a_player2.y_position - 80, &jiucaiheziBlack, NOTSRCERASE);
                putimage(a_player2.x_position, a_player2.y_position - 80, &jiucaihezi, SRCINVERT);
            }
            
            //更新玩家1的状态信息
            outtextxy(20, 20, _T("HP:"));
            outtextxy(20, 40, _T("AP:"));
            if (a_player1.medicine != 0) {

                if (a_player1.medicine == 3) {
                    putimage(20, 60, &xiangpiaopiaoSmallBlack, NOTSRCERASE);
                    putimage(20, 60, &xiangpiaopiaoSmall, SRCINVERT);
                    putimage(40, 60, &xiangpiaopiaoSmallBlack, NOTSRCERASE);
                    putimage(40, 60, &xiangpiaopiaoSmall, SRCINVERT);
                    putimage(60, 60, &xiangpiaopiaoSmallBlack, NOTSRCERASE);
                    putimage(60, 60, &xiangpiaopiaoSmall, SRCINVERT);

                }

                if (a_player1.medicine == 2) {
                    putimage(20, 60, &xiangpiaopiaoSmallBlack, NOTSRCERASE);
                    putimage(20, 60, &xiangpiaopiaoSmall, SRCINVERT);
                    putimage(40, 60, &xiangpiaopiaoSmallBlack, NOTSRCERASE);
                    putimage(40, 60, &xiangpiaopiaoSmall, SRCINVERT);
                }

                if (a_player1.medicine == 1) {
                    putimage(20, 60, &xiangpiaopiaoSmallBlack, NOTSRCERASE);
                    putimage(20, 60, &xiangpiaopiaoSmall, SRCINVERT);
                }
            }

            tmpstr = to_string(a_player1.hp);
            const char* player1HP = tmpstr.c_str();
            outtextxy(60, 20, player1HP);
            tmpstr = to_string(a_player1.ap);
            const char* player1AP = tmpstr.c_str();
            outtextxy(60, 40, player1AP);

            //更新玩家2的状 态信息
            outtextxy(670, 20, _T("HP:"));
            outtextxy(670, 40, _T("AP:"));
            if (a_player2.medicine != 0) {

                if (a_player2.medicine == 3) {
                    putimage(670, 60, &jiucaiheziSmallBlack, NOTSRCERASE);
                    putimage(670, 60, &jiucaiheziSmall, SRCINVERT);
                    putimage(690, 60, &jiucaiheziSmallBlack, NOTSRCERASE);
                    putimage(690, 60, &jiucaiheziSmall, SRCINVERT);
                    putimage(710, 60, &jiucaiheziSmallBlack, NOTSRCERASE);
                    putimage(710, 60, &jiucaiheziSmall, SRCINVERT);

                }

                if (a_player2.medicine == 2) {
                    putimage(670, 60, &jiucaiheziSmallBlack, NOTSRCERASE);
                    putimage(670, 60, &jiucaiheziSmall, SRCINVERT);
                    putimage(690, 60, &jiucaiheziSmallBlack, NOTSRCERASE);
                    putimage(690, 60, &jiucaiheziSmall, SRCINVERT);
                }

                if (a_player2.medicine == 1) {
                    putimage(670, 60, &jiucaiheziSmallBlack, NOTSRCERASE);
                    putimage(670, 60, &jiucaiheziSmall, SRCINVERT);
                }
            }

            tmpstr = to_string(a_player2.hp);
            const char* player2HP = tmpstr.c_str();
            outtextxy(710, 20, player2HP);
            tmpstr = to_string(a_player2.ap);
            const char* player2AP = tmpstr.c_str();
            outtextxy(710, 40, player2AP);
            EndBatchDraw();


            frametime = clock() - starttime;
            if (frametime < myFPS) {
                Sleep(myFPS - frametime);
            }

            if (gameOver == true) {
                break;
                cout << 11111;
            }
            peekmessage(&input, EX_KEY);
            if (input.message == WM_KEYDOWN) {
                switch (input.vkcode) {
                    //玩家1部分
                case 'D':
                    a_player1.a_speed = 6;
                    a_player1.position = true;
                    continue;

                case 'A':
                    a_player1.a_speed = -6;
                    a_player1.position = false;
                    continue;

                case 'W':
                    if (a_player1.y_position == 320) {
                        a_player1.upSpeed = 15;
                        a_player1.upZeroSpeed = -16;
                    }
                    continue;
                case 'J':
                    a_player1.haveMedicine();
                    continue;

                case 'G':
                    a_player1.attack(a_player2);
                    a_player1.atkIfUp = false;
                    continue;
                case 'H':
                    a_player1.Strengthen();
                    continue;


                    //玩家2部分
                case VK_LEFT:
                    a_player2.a_speed = -6;
                    a_player2.position = false;
                    continue;
                    ;

                case VK_RIGHT:
                    a_player2.a_speed = 6;
                    a_player2.position = true;
                    continue;

                case VK_UP:
                    if (a_player2.y_position == 320) {
                        a_player2.upSpeed = 15;
                        a_player2.upZeroSpeed = -16;
                    }
                    continue;

                case VK_NUMPAD4:
                    a_player2.attack(a_player1);
                    a_player2.atkIfUp = false;
                    continue;

                case VK_NUMPAD6:
                    a_player2.haveMedicine();
                    continue;

                case VK_NUMPAD5:
                    a_player2.Strengthen();
                    continue;
                }
            }
            //松开键盘部分
            else if (input.message == WM_KEYUP) {
                switch (input.vkcode) {
                    //玩家1部分
                case 'D':
                    if (a_player1.a_speed >= 0)a_player1.a_speed = 0;
                    continue;

                case 'A':

                    if (a_player1.a_speed <= 0)a_player1.a_speed = 0;
                    continue;

                case 'G':
                    a_player1.atkIfUp = true;
                    continue;

                    //玩家2部分
                case VK_LEFT:
                    if (a_player2.a_speed <= 0)a_player2.a_speed = 0;
                    continue;

                case VK_RIGHT:
                    if (a_player2.a_speed >= 0)a_player2.a_speed = 0;
                    continue;

                case VK_NUMPAD4:
                    a_player2.atkIfUp = true;
                    continue;

                }


            }
            //处理游戏结束（一方把血掉完）是否触发





        }

        if (a_player1.hp <= 0) { outtextxy(380, 20, _T("player2 won")); 
        PlaySound("soundSourse/leirenlose.wav", NULL, SND_FILENAME | SND_ASYNC);
        }
        else if (a_player2.hp <= 0) { outtextxy(370, 20, _T("player1 won")); 
        PlaySound("soundSourse/daolilose.wav", NULL, SND_FILENAME | SND_ASYNC);
        }
        outtextxy(350, 40, _T("click leftmouse to continue"));
        ExMessage input3 = { 0 };
        input.vkcode = 0;
        input1.vkcode = 0;
        input1.message = 0;
        while (true){
            if (peekmessage(&input3, EX_MOUSE)) {
                if (input3.message == WM_LBUTTONDOWN) { 
                    cout << 111;
                    input3.message = 0;
                    break; }
            }
        }
        
        
        EndBatchDraw();
        continue;
    }
}
