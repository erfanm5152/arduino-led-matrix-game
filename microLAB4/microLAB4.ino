#include <Keypad.h>
#include <math.h>

#define R1 2
#define R2 3
#define R3 4
#define R4 5
#define R5 6
#define R6 7
#define R7 8
#define R8 9

#define C1 10
#define C2 11
#define C3 12
#define C4 13
#define C5 A0
#define C6 A1
#define C7 A2
#define C8 A3

#define P1Down A4
#define P1Up A5
#define P2Down 1
#define P2Up 0

int player1 = 3 ;
int player2 = 3 ;

int rowBall = 4 ;
int columnBall = 3;

int ySpeed = 0 ;
int xSpeed = 1 ;

void selectRow(int row){
  if (row == 1) digitalWrite(R1 , LOW); else  digitalWrite(R1 , HIGH);
  if (row == 2) digitalWrite(R2 , LOW); else  digitalWrite(R2 , HIGH);
  if (row == 3) digitalWrite(R3 , LOW); else  digitalWrite(R3 , HIGH);
  if (row == 4) digitalWrite(R4 , LOW); else  digitalWrite(R4 , HIGH);
  if (row == 5) digitalWrite(R5 , LOW); else  digitalWrite(R5 , HIGH);
  if (row == 6) digitalWrite(R6 , LOW); else  digitalWrite(R6 , HIGH);
  if (row == 7) digitalWrite(R7 , LOW); else  digitalWrite(R7 , HIGH);
  if (row == 8) digitalWrite(R8 , LOW); else  digitalWrite(R8 , HIGH);
    
}
void selectColumn(int column , int state){
  if (column == 1) digitalWrite(C1 , state); 
  if (column == 2) digitalWrite(C2 , state); 
  if (column == 3) digitalWrite(C3 , state); 
  if (column == 4) digitalWrite(C4 , state); 
  if (column == 5) digitalWrite(C5 , state); 
  if (column == 6) digitalWrite(C6 , state); 
  if (column == 7) digitalWrite(C7 , state); 
  if (column == 8) digitalWrite(C8 , state); 
}

void setup() {
  pinMode(R1 , OUTPUT);
  pinMode(R2 , OUTPUT);
  pinMode(R3 , OUTPUT);
  pinMode(R4 , OUTPUT);
  pinMode(R5 , OUTPUT);
  pinMode(R6 , OUTPUT);
  pinMode(R7 , OUTPUT);
  pinMode(R8 , OUTPUT);
  pinMode(C1 , OUTPUT);
  pinMode(C2 , OUTPUT);
  pinMode(C3 , OUTPUT);
  pinMode(C4 , OUTPUT);
  pinMode(C5 , OUTPUT);
  pinMode(C6 , OUTPUT);
  pinMode(C7 , OUTPUT);
  pinMode(C8 , OUTPUT);

  pinMode(P1Up , INPUT);
  pinMode(P1Down , INPUT);
  pinMode(P2Up , INPUT);
  pinMode(P2Down , INPUT);

  cli();                      //stop interrupts for till we make the settings
                              /*1. First we reset the control register to amke sure we start with everything disabled.*/
 // This prescalar divides the number of pulses from the system clock by the number you define which could be 8, 64, 256 and so on, and later we will see how to define this prescalar division number.
 //** ba estefade az prescalar tol clock afzayesh miyabad (be ebarati timer ma har prescalar clock (+ 1) mishavad. )
  TCCR1A = 0;                 // Reset entire TCCR1A to 0 //baraye control PWM
  TCCR1B = 0;                 // Reset entire TCCR1B to 0   // baraye tanzim prescalar
 
  /*2. We set the prescalar to the desired value by changing the CS10 CS12 and CS12 bits. */  //*** baraye prescalar timer 1
  TCCR1B |= B00000100;        //Set CS12 to 1 so we get prescalar 256  //*** tebgh jadval
  
  /*3. We enable compare match mode on register A*/  //*** baraye set kardane mode timer ke dar halt compare bashad (yani vaghti timer ta OCR1A shemord yek intrrupt bedahad)
  TIMSK1 |= B00000010;        //Set OCIE1A to 1 so we enable compare match A 
  
  /*4. Set the value of register A to 10000*/
  OCR1A = 10000;             //Finally we set compare register A to this value  ===> 160 ms = 1 / (time palse = 16 / prescalar = 256) * OCR1A = 10000 
  
  sei();                     //Enable back the interrupts
  
}


bool image[8][8] = {
  {false ,false , false , false , false ,false , false , false},
  {false ,false , false , false , false ,false , false , false},
  {false ,false , false , false , false ,false , false , false},
  {false ,false , false , false , false ,false , false , false},
  {false ,false , false , false , false ,false , false , false},
  {false ,false , false , false , false ,false , false , false},
  {false ,false , false , true , false ,false , false , false},
  {false ,false , false , true , false ,false , false , false}
  };
void imageToFalse(){
    for(int i=0 ; i<8 ; i++){
      for(int j=0 ; j<8 ; j++){
          image[i][j] = false;      
      }
  }
}

void show(){
    for(int i=1 ; i<10 ; i++){
    selectRow(i);
      for(int j=1 ; j<9 ; j++){
          selectColumn(j , image[i-1][j-1]);       
      }
    delayMicroseconds(1000);
  }
}

void updateMap(){
  imageToFalse();
  image[player1][0] = true;
  image[player1 + 1][0] = true;
  image[player1 + 2][0] = true;
  
  image[player2][7] = true;
  image[player2 + 1][7] = true;
  image[player2 + 2][7] = true;

  image[rowBall][columnBall] = true;
}

void updatePlayers(){
  if (digitalRead(P1Down)==1){
    if(player1 < 5){
        player1++;
    }

  }
  if (digitalRead(P1Up)==1){
    if (player1 > 0){
        player1--;
    }
  }
  if (digitalRead(P2Down) == 1){
    if(player2 < 5){
        player2++;
    }
  }
  if (digitalRead(P2Up)==1){
    if (player2 > 0){
        player2--;
    }
  }
}

void updateBall(){
  if (columnBall != 7 && columnBall !=0){
    int rowNext = rowBall + ySpeed;
    int columnNext = columnBall + xSpeed;
    if (rowNext == -1 || rowNext == 8){
      rowBall = rowBall;
      ySpeed *=-1;
    }
    else if ((rowNext == player1 || rowNext==player1+1 || rowNext== player1 +2 )
    && columnNext == 0){
      if (rowNext == player1){
        if (ySpeed !=0){
          ySpeed *= -1;
        }else{
          ySpeed = -1;
        }
        xSpeed *= -1;
      }
      else if(rowNext == player1+1){
        xSpeed *= -1;
        ySpeed = 0;
      }
      else if (rowNext == player1 +2){
        if (ySpeed !=0){
          ySpeed *= -1;
        }else{
          ySpeed = 1;
        }
        xSpeed *= -1;
      }
    }else if((rowNext == player2 || rowNext==player2+1 || rowNext== player2 +2 )
    && columnNext == 7){
      if (rowNext == player2){
        if (ySpeed !=0){
          ySpeed *= -1;
        }else{
          ySpeed = -1;
        }
        xSpeed *= -1;
      }
      else if(rowNext == player2+1){
        xSpeed *= -1;
        ySpeed = 0;
      }
      else if (rowNext == player2 +2){
        if (ySpeed !=0){
          ySpeed *= -1;
        }else{
          ySpeed = 1;
        }
        xSpeed *= -1;
      }
    }
    
    rowBall = rowBall + ySpeed;
    columnBall = columnBall + xSpeed;
  }else{
    ySpeed = 0;
    xSpeed *= -1;
    rowBall = 4;
    columnBall = 3;
  }
}

ISR(TIMER1_COMPA_vect){        
  TCNT1  = 0;                  //First, set the timer back to 0 so it resets for next interrupt //** baraye reset kardane timer
  updatePlayers();  
  updateBall();
}

void loop() {
  updateMap();
  show();
} 
