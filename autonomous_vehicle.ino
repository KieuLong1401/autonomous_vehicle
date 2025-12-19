#define TRIG 3
#define ECHO 2

#define MI1 4
#define MI2 5
#define MI3 6
#define MI4 7

#define ENA 8
#define ENB 9

#define IR_RIGHT 11
#define IR_LEFT 10
enum ELastTurn
{
  RIGHT,
  LEFT
};

class Car
{
public:
  ELastTurn static lastTurn;
  bool isTurning = false;
  int speed = 130;
  int stoppingDistance = 10;
  float currentDistance;
  bool rightDetected = false;
  bool leftDetected = false;

  void setMotorSpeed(int speed)
  {
    analogWrite(ENA, speed);
    analogWrite(ENB, speed + 125);
  }

  void setMotorRollDirection(int MI1State, int MI2State, int MI3State, int MI4State)
  {
    digitalWrite(MI1, MI1State);
    digitalWrite(MI2, MI2State);
    digitalWrite(MI3, MI3State);
    digitalWrite(MI4, MI4State);
  }

  void moveForward()
  {
    this->setMotorRollDirection(HIGH, LOW, HIGH, LOW);
    this->isTurning = false;
  }
  void moveBackward()
  {
    this->setMotorRollDirection(LOW, HIGH, LOW, HIGH);
    delay(500);
    this->isTurning = false;
  }
  void turnLeft()
  {
    this->setMotorRollDirection(HIGH, LOW, LOW, HIGH);
    this->isTurning = true;
  }
  void turnRight()
  {
    this->setMotorRollDirection(LOW, HIGH, HIGH, LOW);
    this->isTurning = true;
  }

  float getDistanceFromFrontObstacle()
  {
    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    float duration = pulseIn(ECHO, HIGH);
    float distance = duration * 0.034 / 2;

    return distance;
  }

  bool rightDetect()
  {
    return !digitalRead(IR_RIGHT);
  }
  bool leftDetect()
  {
    return !digitalRead(IR_LEFT);
  }

  void run()
  {
    this->setMotorSpeed(this->speed);
    this->currentDistance = this->getDistanceFromFrontObstacle();
    this->rightDetected = this->rightDetect();
    this->leftDetected = this->leftDetect();

    if (rightDetected && !leftDetected)
    {
      this->turnLeft();
    }
    else if (!rightDetected && leftDetected)
    {
      this->turnRight();
    }
    else
    {
      if (currentDistance <= this->stoppingDistance)
      {
        if (this->isTurning == false)
        {
          Serial.println(Car::lastTurn);
          switch (Car::lastTurn)
          {
          case RIGHT:
          {
            this->turnLeft();
            Car::lastTurn = LEFT;
            break;
          }
          case LEFT:
          {
            this->turnRight();
            Car::lastTurn = RIGHT;
            break;
          }
          }
        }
      }
      else
      {
        this->moveForward();
      }
    }
  }
};

ELastTurn Car::lastTurn = RIGHT;

Car myCar;

void setup()
{
  Serial.begin(9600);

  /*L298N*/
  pinMode(MI1, OUTPUT);
  pinMode(MI2, OUTPUT);
  pinMode(MI3, OUTPUT);
  pinMode(MI4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  /*ultrasonic*/
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  /*IR SENSOR*/
  pinMode(IR_RIGHT, INPUT);
  pinMode(IR_LEFT, INPUT);
}

void loop()
{
  myCar.run();
  delay(80);
}
