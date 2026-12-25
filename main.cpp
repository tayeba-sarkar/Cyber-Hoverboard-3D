#include <GL/freeglut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <fstream>
#include <cstring>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

struct Car {float x,z; int kind; float phase;};
std::vector<Car> objects; float player=0,speed=22,travel=0,score=0,spawn=0; int level=1,health=3; float energy=100,shield=0,immune=0,stage=0,notice=0; const char* names[]={"NEON CITY","CYBER TUNNEL","SKY HIGHWAY","FUTURE METRO","ULTIMATE ESCAPE"}; int best=0,coins=0,state=0,w=1000,h=650,last=0; bool keys[256]={};
bool fullscreen=false, sound=true; int menu=0; const char* options[]={"START RIDE","HOW TO PLAY","TOGGLE SOUND","EXIT"};
void saveBest(){std::ofstream f("highscore.txt");f<<best;}
void cue(int n){
#ifdef _WIN32
if(sound) PlaySoundA(n==0?"SystemAsterisk":n==1?"SystemExclamation":"SystemHand",NULL,SND_ALIAS|SND_ASYNC|SND_NODEFAULT);
#endif
}
void box(float x,float y,float z,float a,float b,float c,float r,float g,float bl){glColor3f(r,g,bl);glPushMatrix();glTranslatef(x,y,z);glScalef(a,b,c);glutSolidCube(1);glPopMatrix();}
float jump=0,vy=0;
void sphere(float x,float y,float z,float a,float b,float c,float r,float g,float bl){glPushMatrix();glTranslatef(x,y,z);glScalef(a,b,c);glColor3f(r,g,bl);glutSolidSphere(1,24,16);glPopMatrix();}
void limb(float x,float y,float z,float angle,float len,float rad){glPushMatrix();glTranslatef(x,y,z);glRotatef(angle,1,0,0);sphere(0,-len*.5,0,rad,len*.58,rad,.055,.075,.14);sphere(0,-len*.82,0,rad*1.05,rad*.7,rad*1.05,.62,.44,.18);glPopMatrix();}
void car(float x,float z,bool p){glPushMatrix();glTranslatef(x,p?jump:0,z);if(p)glRotatef((keys['a']?15:0)-(keys['d']?15:0),0,0,1);
// Layered board and luminous trim
sphere(0,.40,0,.68,.14,1.48,.45,.52,.61);sphere(0,.49,0,.60,.10,1.36,.055,.08,.16);sphere(0,.31,0,.53,.045,1.15,.05,.9,1);
for(int i=-1;i<=1;i+=2){sphere(i*.48,.40,.68,.12,.065,.55,.60,.78,.90);sphere(i*.40,.32,.98,.16,.075,.22,.05,.95,1);box(i*.24,.56,.25,.30,.05,.66,.16,.20,.30);limb(i*.23,1.10,.12,-32,.46,.14);limb(i*.23,.75,.35,35,.32,.12);sphere(i*.23,.59,.19,.15,.10,.26,.08,.11,.20);}
glPushMatrix();glTranslatef(0,1.37,.03);glRotatef(-18,1,0,0);sphere(0,0,0,.35,.43,.22,.06,.08,.16);sphere(0,.03,.19,.28,.26,.07,.22,.26,.32);box(0,.05,.25,.32,.055,.03,.55,.68,.80);for(int i=-1;i<=1;i+=2){glPushMatrix();glTranslatef(i*.33,.22,0);glRotatef(i*40,0,0,1);sphere(0,0,0,.17,.16,.16,.17,.20,.32);limb(0,0,0,-35,.38,.11);sphere(0,-.40,-.19,.11,.12,.12,.08,.11,.19);glPopMatrix();}sphere(0,.53,-.02,.25,.29,.25,.045,.06,.12);sphere(0,.56,-.19,.22,.115,.12,.30,.55,.76);sphere(0,.56,.21,.17,.055,.035,.04,.9,1);glPopMatrix();glPopMatrix();}
void glow(float x,float z,float r,float red,float green,float blue){glDepthMask(GL_FALSE);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glBegin(GL_TRIANGLE_FAN);glColor4f(red,green,blue,.35);glVertex3f(x,.035,z);glColor4f(red,green,blue,0);for(int i=0;i<=40;i++){float a=i*6.2831853f/40;glVertex3f(x+cos(a)*r,.035,z+sin(a)*r*2);}glEnd();glDisable(GL_BLEND);glDepthMask(GL_TRUE);}
void sky(){glDisable(GL_DEPTH_TEST);glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();glBegin(GL_QUADS);glColor3f(.42,.48,.58);glVertex2f(-1,-1);glVertex2f(1,-1);glColor3f(.055,.13,.25);glVertex2f(1,1);glVertex2f(-1,1);glEnd();glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(GL_MODELVIEW);glEnable(GL_DEPTH_TEST);}
void text(float x,float y,const char*s){glRasterPos2f(x,y);while(*s)glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,*s++);}
void uiRect(float x,float y,float a,float b,float r,float g,float bl){glColor3f(r,g,bl);glRectf(x,y,x+a,y+b);}
void big(float x,float y,const char* t,float scale){glPushMatrix();glTranslatef(x,y,0);glScalef(scale,scale,1);glLineWidth(2);while(*t)glutStrokeCharacter(GLUT_STROKE_ROMAN,*t++);glLineWidth(1);glPopMatrix();}
void bar(float x,float y,float a,float v,float r,float g,float b){uiRect(x,y,a,7,.16,.22,.30);uiRect(x,y,a*std::max(0.f,std::min(1.f,v)),7,r,g,b);}
void reset(){std::fill(keys,keys+256,false);objects.clear();player=travel=score=spawn=0;coins=0;jump=vy=0;speed=22;level=1;health=3;energy=100;shield=immune=stage=notice=0;state=1;}
void display(){glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);sky();glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(65.,double(w)/h,.1,220);glMatrixMode(GL_MODELVIEW);glLoadIdentity();gluLookAt(player*.30,4.5+jump*.3,10+(speed-22)*.08,player*.15,1,-25,0,1,0);// Layered skyline, glass facades, sidewalks and street furniture
for(int j=0;j<28;j++){float x=(j-14)*7.f;float ht=12+(j*19%37);box(x,ht*.5,-170,6,ht,8,.10,.17,.26);}
box(0,-.25,-75,14,.4,170,.095,.115,.14);
for(int i=-1;i<=1;i+=2){box(i*8,-.04,-75,2,.4,170,.28,.34,.40);box(i*7,.14,-75,.13,.14,170,.55,.65,.72);
for(int j=0;j<22;j++){float z=-j*8+fmod(travel,8);float ht=9+(j*17%25);float x=i*(12+j%3);float bw=4.6+(j%3)*.5;box(x,ht/2,z,bw,ht,6,.12,.20,.30);box(x,ht*.5,z+3.02,bw*.86,ht*.94,.05,.18,.31,.43);
for(int k=1;k<ht;k+=2){float c=.27f+(k%4)*.07f;for(int n=-1;n<=1;n++){box(x-i*(bw*.5+.02),k,z+n*1.65,.04,1.55,1.45,c*.65,c,.52);box(x+n*bw*.27,k,z+3.06,bw*.23,1.5,.04,c*.75,c,.60);}box(x,k+.85,z+3.10,bw,.065,.08,.12,.18,.24);}
box(x,ht+.06,z,bw+.12,.12,6.1,.46,.56,.66);if(j%3==0)box(x,ht+1,z,.13,2,.13,.7,.8,.9);
box(i*7.8,2.4,z,.10,4.8,.10,.37,.43,.49);box(i*7.35,4.8,z,1,.12,.22,.48,.55,.62);box(i*7.35,4.72,z,.85,.06,.18,.88,.91,.78);
if(j%2==0){box(i*8.5,.6,z+3,.18,1.2,.18,.25,.20,.14);sphere(i*8.5,1.65,z+3,.65,.9,.65,.13,.31,.29);}}
}
for(int j=0;j<30;j++)for(int i=-1;i<=1;i+=2)box(i*2.2,.02,-j*6+fmod(travel,6),.075,.04,2.8,.78,.82,.86);
if(level==2||level==5){for(int j=0;j<16;j++){float z=-j*10+fmod(travel,10);box(0,7,z,15,.2,.3,.65,.76,.9);for(int i=-1;i<=1;i+=2)box(i*7,3.5,z,.2,7,.3,.25,.48,.65);}}if(level==3){for(int j=0;j<18;j++)for(int i=-1;i<=1;i+=2)box(i*8,-3,-j*9+fmod(travel,9),.4,5,.4,.1,.5,.9);}if(level==4){for(int j=0;j<12;j++)box(0,8,-j*14+fmod(travel,14),16,.3,.5,.9,.6,.1);}for(int j=0;j<12;j++){float z=-j*12+fmod(travel,12);glow(-6.5,z,.65,.32,.55,.75);glow(6.5,z,.65,.32,.55,.75);}glow(player,3,1.25,.22,.65,.95);car(player,3,true);if(state==0||state==1){car(-4.4,-12-5*sin(travel*.035),false);car(4.4,-22-6*cos(travel*.025),false);}if(shield>0){glPushMatrix();glTranslatef(player,1+jump,3);glColor3f(.2,1,.8);glutWireSphere(1.4,16,12);glPopMatrix();}for(int i=0;i<18;i++){float t=fmod(travel*.08f+i*.13f,1.f);sphere(player+((i%3)-1)*.24f,jump+.25f,4.1f+t*2.5f,.055*(1-t)+.02,.055,.16,.15,.8*(1-t),1);}for(auto &o:objects){if(o.kind==1||o.kind==2||o.kind==3){glPushMatrix();glTranslatef(o.x,1,o.z);glRotatef(travel*8,0,1,0);if(o.kind==1)glColor3f(1,.8,.05);else if(o.kind==2)glColor3f(.1,1,.7);else glColor3f(.2,.5,1);glutSolidTorus(.13,.43,12,24);glPopMatrix();}else if(o.kind==4){box(o.x,1,o.z,2.4,.18,.4,1,.1,.2);}else if(o.kind==5){box(o.x,1.3,o.z,2.5,2.6,7,.25,.3,.5);box(o.x,1.7,o.z+3.51,2,.6,.05,.1,.9,1);}else {box(o.x,.55,o.z,1.8,1.1,1.3,.8,.15,.35);box(o.x,1.13,o.z,1.8,.08,1.3,1,.7,.1);}}glDisable(GL_DEPTH_TEST);glMatrixMode(GL_PROJECTION);glLoadIdentity();gluOrtho2D(0,w,0,h);glMatrixMode(GL_MODELVIEW);glLoadIdentity();char s[160];float u=w/1000.f,v=h/650.f;glPushMatrix();glScalef(u,v,1);
if(state==1||state==2){uiRect(18,555,265,76,.035,.065,.105);glColor3f(.65,.8,.92);sprintf(s,"SECTOR %02d / 05  |  %s",level,names[level-1]);text(30,610,s);sprintf(s,"SCORE %06d   COINS %d",int(score),coins);text(30,582,s);bar(30,564,240,stage/650,.3,.75,.95);
uiRect(745,555,237,76,.035,.065,.105);glColor3f(.8,.88,.96);text(758,610,"VITALS");for(int i=0;i<3;i++)uiRect(758+i*37,589,30,9,i<health?.35:.15,i<health?.8:.2,i<health?.9:.25);text(880,585,shield>0?"SHIELD":"ARMOR");bar(758,566,210,energy/100,.35,.7,1);
uiRect(795,22,187,112,.035,.065,.105);glColor3f(.85,.94,1);sprintf(s,"%03d",int(speed*5));big(810,60,s,.38);text(812,37,"KM/H  /  NITRO");bar(810,26,150,energy/100,.35,.75,1);glColor3f(.8,.88,.96);text(22,22,"A / D  STEER     SPACE  JUMP     W  BOOST     P  PAUSE");if(notice>0){glColor3f(.8,.9,1);text(420,470,names[level-1]);}}
if(state!=1){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glColor4f(.025,.045,.075,.91);glRectf(0,0,480,650);glDisable(GL_BLEND);uiRect(38,566,65,4,.95,.69,.35);glColor3f(.65,.8,.95);text(38,580,"NEO DISTRICT  /  RACING SERIES");glColor3f(.91,.95,1);big(38,505,"CYBER",.48);big(38,450,"HOVERBOARD",.35);glColor3f(.55,.78,.95);text(40,415,"MODERN CINEMATIC EDITION  /  V6");
if(state==0){for(int i=0;i<4;i++){float y=340-i*60;if(menu==i){uiRect(38,y-13,390,44,.13,.24,.36);uiRect(38,y-13,4,44,.95,.69,.35);}glColor3f(.86,.92,1);text(60,y,options[i]);}sprintf(s,"PERSONAL BEST  %06d",best);glColor3f(.65,.8,.95);text(40,85,s);text(40,45,"ARROWS  /  ENTER TO SELECT");}
else if(state==5){glColor3f(.85,.92,1);text(40,340,"A/D or arrows: steer | SPACE: jump");text(40,290,"W: boost | S: brake | P: pause");text(40,240,"F: fullscreen | M: sound | ESC: exit");text(40,150,"ENTER: return to menu");}
else {glColor3f(.85,.92,1);text(40,340,state==2?"PAUSED":state==4?"MISSION COMPLETE":"GAME OVER");text(40,280,state==2?"P or ENTER to resume":"ENTER or R to ride again");text(40,220,"B: main menu");}}
glPopMatrix();glEnable(GL_DEPTH_TEST);glutSwapBuffers();}
void tick(int){int now=glutGet(GLUT_ELAPSED_TIME);float dt=std::min(.05f,(now-last)/1000.f);last=now;if(state==1){shield=std::max(0.f,shield-dt);immune=std::max(0.f,immune-dt);notice=std::max(0.f,notice-dt);if(jump>0||vy>0){jump+=vy*dt;vy-=12*dt;if(jump<0){jump=0;vy=0;}}bool boost=keys['w']&&energy>1;energy=std::max(0.f,std::min(100.f,energy+(boost?-24.f:9.f)*dt));speed=boost?42:keys['s']?12:22+level*3;player=std::max(-5.3f,std::min(5.3f,player+((keys['d']?1:0)-(keys['a']?1:0))*dt*9));travel+=speed*dt;score+=speed*dt;stage+=speed*dt;if(stage>=650){stage=0;objects.clear();if(level==5)state=4;else{level++;notice=3;health=std::min(3,health+1);}}spawn-=dt;if(spawn<=0&&state==1){int r=rand()%12;int kind=r<3?1:r==3?2:r==4?3:level==4?5:level==2||level==5?4:0;objects.push_back({float((rand()%3-1)*4.4),-100,kind,float(rand()%100)});spawn=1.05f-level*.09f+rand()%5*.08f;}for(auto &o:objects){o.z+=speed*dt;if(o.kind==4)o.x=4.5f*sin(travel*.035f+o.phase);if(std::abs(o.z-3)<(o.kind==5?4.5f:1.6f)&&std::abs(o.x-player)<(o.kind==5?1.5f:1.15f)){if(o.kind==1){coins++;score+=100;cue(0);o.z=30;}else if(o.kind==2){shield=8;cue(0);o.z=30;}else if(o.kind==3){energy=100;o.z=30;}else if((jump<.85f||o.kind==5)&&immune<=0){if(shield>0)shield=0;else {health--;cue(1);}immune=2;o.z=30;if(health<=0)state=3;}}}objects.erase(std::remove_if(objects.begin(),objects.end(),[](Car o){return o.z>20;}),objects.end());if(int(score)>best){best=int(score);if(state==3||state==4)saveBest();}}glutPostRedisplay();glutTimerFunc(16,tick,0);}
void down(unsigned char k,int,int){if(k>='A'&&k<='Z')k+=32;if(k==27){saveBest();exit(0);}if(k=='f'){fullscreen=!fullscreen;if(fullscreen)glutFullScreen();else {glutReshapeWindow(1000,650);glutPositionWindow(50,50);}}if(k=='m')sound=!sound;if(k=='b'){saveBest();state=0;return;}if(k=='r'){reset();return;}if(k==13||k==10){if(state==0){if(menu==0)reset();else if(menu==1)state=5;else if(menu==2){sound=!sound;cue(0);}else {saveBest();exit(0);}}else if(state==5)state=0;else if(state==2)state=1;else if(state!=1)reset();return;}if(k==' '&&state==1&&jump==0)vy=6;if(k=='p'&&(state==1||state==2))state=state==1?2:1;keys[k]=true;}
void up(unsigned char k,int,int){if(k>='A'&&k<='Z')k+=32;keys[k]=false;}
void special(int k,int,int){if(state==0){if(k==GLUT_KEY_UP)menu=(menu+3)%4;if(k==GLUT_KEY_DOWN)menu=(menu+1)%4;}else if(state==1){if(k==GLUT_KEY_LEFT)keys['a']=true;if(k==GLUT_KEY_RIGHT)keys['d']=true;}}
void specialUp(int k,int,int){if(k==GLUT_KEY_LEFT)keys['a']=false;if(k==GLUT_KEY_RIGHT)keys['d']=false;}
void reshape(int a,int b){w=a;h=std::max(1,b);glViewport(0,0,w,h);}int main(int argc,char**argv){std::ifstream f("highscore.txt");f>>best;f.close();glutInit(&argc,argv);glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH|GLUT_MULTISAMPLE);glutInitWindowSize(w,h);glutCreateWindow("Cyber Hoverboard 3D - Modern Cinematic V6");glClearColor(.025,.015,.08,1);glEnable(0x809D);glEnable(GL_DEPTH_TEST);glutDisplayFunc(display);glutReshapeFunc(reshape);glutKeyboardFunc(down);glutKeyboardUpFunc(up);glutSpecialFunc(special);glutSpecialUpFunc(specialUp);last=glutGet(GLUT_ELAPSED_TIME);glutTimerFunc(16,tick,0);glutCloseFunc(saveBest);glutMainLoop();}
