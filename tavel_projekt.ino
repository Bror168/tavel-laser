#include <Servo.h>

Servo servo_x;
Servo servo_y;
// 140*200 dimention av tavlan
// faktiska dimentionewr (walbreak utanför värket) 200*260

int laser[2]= {0,0};
int pryl[3]= {0,0,100};


const int n_borders=3;
int borders[n_borders][4] = { //{x1,y1,x2,y2} vnh,höh
    {0, 0, 1, 2},
    {-1, -3, -3, -1},
    {1, 2, 10, 20}
};

void kolition(int areas[n_borders][4]){
  for (int i=0; i < n_borders; i++){
    if (laser[0] < areas[i][2] && laser[0] > areas[i][0] && laser[1] < areas[i][3] && laser[1] > areas[i][1]){
      
      if (areas[i][2]-laser[0]<5 || laser[0]-areas[i][0]<5){ 
        if (areas[i][2]-laser[0]<laser[0]-areas[i][0]){
          laser[0]=areas[i][2];
        }
        else{
          laser[0]=areas[i][0];
        }
      }
      else{ 
        if (areas[i][3]-laser[1]<laser[1]-areas[i][1]){
          laser[1]=areas[i][3];
        }
        else{
          laser[1]=areas[i][1];
        }
      }
    }
  }
}

void movment(int array[2]){ 
}

float theta_x(){
  int a=pryl[0]-laser[0];
  int b=pryl[2];
  int theta=atan(a/b);
  return theta;
}

float theta_y(){
  int a=pryl[1]-laser[1];
  int b=pryl[2];
  int theta=atan(a/b);
  return theta;
}

void setup(){
   servo_x.attach(8);
   servo_y.attach(9);

   servo_x.write(90);
   servo_y.write(90);
}

void loop(){
  //movment();
  kolition(borders);

  servo_x.write(theta_x());
  servo_y.write(theta_y());
  delay(15);
}
