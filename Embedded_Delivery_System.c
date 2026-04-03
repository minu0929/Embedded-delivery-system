*********************************************************************************************************
*                                             INCLUDE FILES
*********************************************************************************************************
#include <includes.h> // 프로젝트에 필요한 모든 헤더 파일

int mode = 0; // 각 상태(짐 내릴 때, 짐 실을 때, 주행중일 때)를 나태내기 위한 변수
*********************************************************************************************************
*                                             DEFINES
*********************************************************************************************************
#define  	TASK_STK_SIZE		OS_TASK_DEF_STK_SIZE     // 각 작업(Task)의 스택 크기를 설정. OS가 사용하는 기본 스택 크기를 사용.
#define  	N_TASKS       		20	// 생성할 동일한 작업의 수를 정의. 코드에서 최대 20개의 작업이 생성될 수 있음.

#define	TASK_START_ID       0	// 시작 작업(TaskStart)의 ID를 정의.
#define	TASK_1_ID           1      // 작업 1(Task1)의 ID를 정의.
#define	TASK_2_ID           2      // 작업 2(Task1)의 ID를 정의.
#define	TASK_3_ID           3      // 작업 3(Task1)의 ID를 정의.
#define	TASK_4_ID           4      // 작업 4(Task1)의 ID를 정의.
#define	TASK_5_ID           5      // 작업 5(Task1)의 ID를 정의.
#define	TASK_6_ID           6      // 작업 6(Task1)의 ID를 정의.
#define	TASK_7_ID           7      // 작업 7(Task1)의 ID를 정의.

#define	TASK_START_PRIO    10   // 시작 작업(TaskStart)의 우선순위를 정의. 숫자가 낮을수록 높은 우선순위를 가짐.
#define	TASK_1_PRIO        11    // 작업 1(Task1)의 우선순위를 정의.
#define	TASK_2_PRIO        12    // 작업 2(Task1)의 우선순위를 정의.
#define	TASK_3_PRIO        13    // 작업 3(Task1)의 우선순위를 정의.
#define	TASK_4_PRIO        14    // 작업 4(Task1)의 우선순위를 정의.
#define	TASK_5_PRIO        15    // 작업 5(Task1)의 우선순위를 정의.
#define	TASK_6_PRIO        16    // 작업 6(Task1)의 우선순위를 정의.
#define	TASK_7_PRIO        17    // 작업 7(Task1)의 우선순위를 정의.
*********************************************************************************************************
*                                             DATA TYPES
*********************************************************************************************************
typedef struct {  // 각 작업의 데이터를 저장하기 위한 구조체 정의.
    char    TaskName[30]; // 작업의 이름을 저장할 문자열 배열. 최대 30글자까지 가능.
    INT16U  TaskCtr;  // 작업이 실행된 횟수를 저장할 변수. (unsigned 16비트 정수)
    INT16U  TaskExecTime; // 작업이 실행된 시간을 저장할 변수. (unsigned 16비트 정수)
    INT32U  TaskTotExecTime; // 작업이 실행된 총 시간을 저장할 변수. (unsigned 32비트 정수)
} TASK_USER_DATA; // 데이터 타입 이름을 `TASK_USER_DATA`로 정의.
**************************************************************************************************************
*                                               VARIABLES
*************************************************************************************************************
OS_STK	TaskStartStk[TASK_STK_SIZE]; // TaskStart 작업의 스택을 저장할 배열. 크기는 TASK_STK_SIZE로 설정.
OS_STK	Task1Stk[TASK_STK_SIZE];				// Task #1    task stack
OS_STK	Task2Stk[TASK_STK_SIZE];				// Task #2    task stack
OS_STK	Task3Stk[TASK_STK_SIZE];				// Task #3    task stack
OS_STK	Task4Stk[TASK_STK_SIZE];				// Task #4    task stack
OS_STK	Task5Stk[TASK_STK_SIZE];				// Task #5    task stack
OS_STK	Task6Stk[TASK_STK_SIZE];				// Task #6    task stack
OS_STK	Task7Stk[TASK_STK_SIZE];				// Task #7    task stack

OS_EVENT* GLcdSem; // GLCD(그래픽 LCD) 접근을 위한 세마포어 객체. 동시 접근 방지를 위해 사용.
OS_EVENT* AckMbox;
OS_EVENT* TxMbox; // Task1에서 Task2로 메시지를 전달하는 메일박스.
OS_EVENT* DispSem;
OS_EVENT   *Tx1Mbox;                         // Task2에서 Task3로 메시지를 전달하는 메일박스. 
OS_EVENT   *Tx2Mbox;                         // Task3에서 Task4로 메시지를 전달하는 메일박스.
OS_EVENT   *Tx3Mbox;                         // Task4에서 Task7로 메시지를 전달하는 메일박스.

extern	__IO	uint16_t        ADCConvertedValue[5];
**************************************************************************************************************
* 									FUNCTION PROTOTYPES
*************************************************************************************************************
void  TaskStart(void* data);					// Function prototypes of Startup task  
void  Task1(void* data);						// Function prototypes of task1
void  Task2(void* data);						// Function prototypes of task2
void  Task3(void* data);						// Function prototypes of task3
void  Task4(void* data);						// Function prototypes of task4
void  Task5(void* data);						// Function prototypes of task5
void  Task6(void* data);						// Function prototypes of task6
void  Task7(void* data);						// Function prototypes of task6

void	Delay(void);
**************************************************************************************************************
*                                                MAIN
*************************************************************************************************************
int main(void)
{

    INT8U  os_err = 0; // OS 함수 호출의 오류 값을 저장할 변수. 초기값은 0.

    os_err = os_err; // 컴파일러 경고 방지를 위한 코드. 실제 기능은 없음.

    BSP_Init(); // 보드 초기화 함수 호출. 하드웨어 설정 및 초기화 수행.

    // LCD
    DelayMS(300); // 300ms 대기. LCD 초기화를 위한 안정화 시간 제공.
    GLCD_init(); // 그래픽 LCD(GLCD) 초기화 함수 호출.
    GLCD_clear(); // GLCD 화면 초기화. 이전 데이터를 모두 지움.
    GLCD_xy(0, 0); printf("Delivery vehicle     "); // GLCD 첫 줄에 “Delivery vehicle” 출력
    GLCD_xy(1, 0); printf("                     "); // 2번째 줄에 레이아웃 조정용 공백 출력
    GLCD_xy(2, 0); printf("room 1:           kg "); // 3번째 줄에 room1의 무게를 출력.
    GLCD_xy(3, 0); printf("room 2:           kg "); // 4번째 줄에 room2의 무게를 출력.
    GLCD_xy(4, 0); printf("distance:         m  "); // 5번째 줄에 거리 수치를 출력.



    LCD_initialize();                        // 문자형 LCD(LCD) 초기화 함수 호출.
    //0123456789012345                    // LCD 레이아웃에 맞춘 문자열 배치를 위한 

    OSInit();                               // uC/OS-II 운영체제 초기화 함수 호출.

    KeyInit();        // 키 입력 초기화 함수 호출. 하드웨어 키 설정 및 인터럽트 초기화.

    os_err = OSTaskCreate(TaskStart, (void*)0, (void*)&TaskStartStk[TASK_STK_SIZE - 1], 0); // TaskStart 작업 생성. 스택은 TaskStartStk 사용, 우선순위는 0.

    OSStart();                                      /* Start multitasking                               */

    return 0; // 메인 함수 종료. 운영체제가 실행을 계속 관리하기 때문에 사실상 도달하지 않음.
}
*************************************************************************************************************
*                                              STARTUP TASK
*************************************************************************************************************
void TaskStart(void* pdata)
{
    //	INT8U  err; 
    OS_CPU_SR cpu_sr;              // CPU 상태 레지스터를 저장하기 위한 변수 선언.

    pdata = pdata;                                    /* Prevent compiler warning                         */

    OS_ENTER_CRITICAL(); // 임계 영역 진입. 인터럽트를 비활성화하여 동기화 작업 수행.
    SysTick_Configuration();      // 1ms systick
    OS_EXIT_CRITICAL(); // 임계 영역 종료. 인터럽트를 다시 활성

    OSStatInit();		// Initialize uC/OS-II's statistics  

    AckMbox = OSMboxCreate((void*)0);			// Create 2 message mailboxes
    Tx1Mbox = OSMboxCreate((void*)0); // 작업 간 메시지 교환을 위한 메일박스(Tx1Mbox) 생성.
    Tx2Mbox = OSMboxCreate((void*)0); // 작업 간 메시지 교환을 위한 메일박스(Tx2Mbox) 생성.
    Tx3Mbox = OSMboxCreate((void*)0); // 작업 간 메시지 교환을 위한 메일박스(Tx3Mbox) 생성.
    TxMbox = OSMboxCreate((void*)0); // 작업 간 메시지 교환을 위한 메일박스(TxMbox) 생성.

    GLcdSem = OSSemCreate(1); // 세마포어 생성. 초기 값 1. GLCD 접근 동기화를 위해 사용.

    OSTaskCreate(Task1, (void*)0, (void*)&Task1Stk[TASK_STK_SIZE - 1], TASK_1_PRIO);
// Task1 작업 생성. 스택은 Task1Stk 사용
    OSTaskCreate(Task2, (void*)0, (void*)&Task2Stk[TASK_STK_SIZE - 1], TASK_2_PRIO);
 // Task2 작업 생성. 스택은 Task2Stk 사용
    OSTaskCreate(Task3, (void*)0, (void*)&Task3Stk[TASK_STK_SIZE - 1], TASK_3_PRIO);
 // Task3 작업 생성. 스택은 Task3Stk 사용
    OSTaskCreate(Task4, (void*)0, (void*)&Task4Stk[TASK_STK_SIZE - 1], TASK_4_PRIO); // Task4 작업 생성. 스택은 Task4Stk 사용
    OSTaskCreate(Task5, (void*)0, (void*)&Task5Stk[TASK_STK_SIZE - 1], TASK_5_PRIO); // Task5 작업 생성. 스택은 Task5Stk 사용
    OSTaskCreate(Task6, (void*)0, (void*)&Task6Stk[TASK_STK_SIZE - 1], TASK_6_PRIO); // Task6 작업 생성. 스택은 Task6Stk 사용
    OSTaskCreate(Task7, (void*)0, (void*)&Task7Stk[TASK_STK_SIZE - 1], TASK_7_PRIO); // Task7 작업 생성. 스택은 Task7Stk 사용


    for (;;) {

        OSCtxSwCtr = 0;
        OSTimeDlyHMSM(0, 0, 1, 0);                      //* Wait one second                                  
    }
}
**************************************************************************************************************
*                                             TASKS
*************************************************************************************************************
void Task1(void* data) // LOADING, UNLOADING 과정 중, room 1의 짐을 싣고 내릴 때의 짐 칸 무게 표현 +  (짐을 다 싣거나 내릴 때 메일 박스 전송)
{
    INT8U	err;               // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.
    data = data;                 // 매개변수 사용 방지 경고 제거.
    int cargo1 = 0;              // cargo1의 초기값 설정
    for (;;) {

        OSSemPend(GLcdSem, 0, &err); // GLCD 사용을 위한 세마포어 획득. 다른 작업이 GLCD를 사용할 수 없게 함.
        GLCD_xy(2, 8); printf("%4d", ADCConvertedValue[2] / 1000); // VR1 값을 GLCD의 2행 8열에 출력.
        GLCD_xy(2, 12); // 공백을 GLCD 2행 12열에 출력
        OSSemPost(GLcdSem); // GLCD 세마포어 반환. 다른 작업이 GLCD를 사용할 수 있게 함.

        if (mode == 0) // loading 과정에서
        {
            if (ADCConvertedValue[2] > 4090) // 짐이 가득 차면
                cargo1 = 1; // 짐이 가득 찼다고 알림
            else // 짐이 가득 안 차면
                cargo1 = 0; // loading 상태 유지

        }
        else if (mode == 2) // unloading 과정에서
        {
            if (ADCConvertedValue[2] < 5) // 짐을 다 내리면
                cargo1 = 0; // 짐 칸이 비었다고 알림
            else // 짐을 다 안내리면
                cargo1 = 2; // unloading 상태 유지
        }
        OSMboxPost(Tx1Mbox, (void*)&cargo1); // cargo1 메일 박스 전송
        OSTimeDlyHMSM(0, 0, 0, 100); // 100ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보.
    }
}

void Task2(void* data) // LOADING, UNLOADING 과정 중, room 2의 짐을 싣고 내릴 때의 짐 칸 무게 표현 + (짐을 다 싣거나 내릴 때 메일 박스 전송), task1과 구조 동일
{
    INT8U	err; // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.
    data = data; // 매개변수 사용 방지 경고 제거.
    int cargo2 = 0; // cargo1의 초기값 설정

    for (;;) {

        OSSemPend(GLcdSem, 0, &err); // GLCD 사용을 위한 세마포어 획득. 다른 작업이 GLCD를 사용할 수 없게 함.
        GLCD_xy(3, 8); printf("%4d", ADCConvertedValue[3] / 1000); // VR2 값을 GLCD의 3행 8열에 출력.
        GLCD_xy(3, 12); // 공백을 GLCD 3행 12열에 출력
        OSSemPost(GLcdSem); // GLCD 세마포어 반환. 다른 작업이 GLCD를 사용할 수 있게 함.

        if (mode == 0) // loading 과정에서
        {
            if (ADCConvertedValue[3] > 4090) // 짐이 가득 차면
                cargo2 = 1; // 짐이 가득 찼다고 알림
            else // 짐이 가득 안차면
                cargo2 = 0; // loading 상태 유지

        }
        else if (mode == 2) // unloading 과정에서
        {
            if (ADCConvertedValue[3] < 5) // 짐을 다 내리면
                cargo2 = 0; // 짐 칸이 비었다고 알림
            else
                cargo2 = 2; // unloading 상태 유지
        }
        OSMboxPost(Tx2Mbox, (void*)&cargo2); // cargo2 메일 박스 전송
        OSTimeDlyHMSM(0, 0, 0, 100); // 100ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보.
    }
}

void Task3(void* data)
{
    INT8U	err = 0; // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.
    err = err;
    data = data; // 매개변수 사용 방지 경고 제거.
    int* cargo1, * cargo2; // task1, 2에서 보낸 메일 박스 상태 저장용

    for (;;) {
        cargo1 = (int*)OSMboxPend(Tx1Mbox, 0, &err); // Task1로부터 메시지 수신.
        cargo2 = (int*)OSMboxPend(Tx2Mbox, 0, &err); // Task2로부터 메시지 수신.

        if ((mode == 2) && (*cargo1 == 0) && (*cargo2 == 0)) // unloading 상태 중 짐을 다 내리면
        {
            mode = 1; // 원점으로 돌아가는 driving 상태
            LED_OFF(2); // led 2 off
        }
        else if ((mode == 0) && (*cargo1 == 1) && (*cargo2 == 1)) // loading 상태 중 짐을 다 실으면
        {
            mode = 1; // 목적지로 이동하는 driving 상태
            LED_OFF(0); // led 0 off
        }
        OSTimeDlyHMSM(0, 0, 0, 100); // 100ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보.
    }
}

void Task4(void* data)
{
    INT8U	err; // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.
    data = data; // 매개변수 사용 방지 경고 제거
    int arrive = 0; // 목적지에 도착했는지 상태를 저장하는 변수

    for (;;) {
        if (mode == 1) // Driving중이라면
        {
            OSSemPend(GLcdSem, 0, &err); // GLCD 사용을 위한 세마포어 획득. 다른 작업이 GLCD를 사용할 수 없게 함.
            GLCD_xy(4, 8); printf("%4d", ADCConvertedValue[4] / 100); // VR3 값을 GLCD의 4행 8열에 출력.
            GLCD_xy(4, 12); // 공백을 GLCD 3행 12열에 출력
            OSSemPost(GLcdSem); // GLCD 세마포어 반환. 다른 작업이 GLCD를 사용할 수 있게 함
            if ((arrive == 0) && (ADCConvertedValue[4] > 4092)) // 목적지 도착할 시
            {
                arrive = 1; // 도착했다고 상태 저장
                OSMboxPost(Tx3Mbox, (void*)&arrive); // 도착했다고 메일 박스 전송
            }
            else if ((arrive == 1) && (ADCConvertedValue[4] < 3)) // 배송 후 원점 복귀
            {
                arrive = 0; // 복귀했다고 상태 저장
                OSMboxPost(Tx3Mbox, (void*)&arrive); // 복귀했다고 상태 저장
            }
        }
        OSTimeDlyHMSM(0, 0, 0, 100); // 100ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보.        
    }
}

void Task5(void* data)
{
    INT8U	err = 0; // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.

    err = err;
    data = data; // 매개변수 사용 방지 경고 제거

    for (;;) {

        if (mode == 0) // loading 상태이면
        {
            LED_TOGGLE(0); // led 0 토글
            OSTimeDlyHMSM(0, 0, 1, 0); // 1s 대기. 다른 작업들이 실행될 수 있게 CPU 양보.
        }
           
        else if (mode == 1) // driving 상태이면
        {
            LED_TOGGLE(1); // led 0 토글
            OSTimeDlyHMSM(0, 0, 0, 500); // 500ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보.
        }
        if (mode == 2) // unloading 상태이면
        {
            LED_TOGGLE(2); // led 2 토글
            OSTimeDlyHMSM(0, 0, 0, 250); // 250ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보.
        }
    }
}

void Task6(void* data)
{
    INT8U	err = 0; // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.
    err = err;
    data = data; // 매개변수 사용 방지 경고 제거.

    for (;;) {

        if (mode == 0) // loading 상태이면
            LCD_string(0x80, (uint8_t*)"LOADING     "); // lcd에 "LOADING" 출력
        else if (mode == 1) // driving 상태이면
            LCD_string(0x80, (uint8_t*)"DRIVING     "); // lcd에 "DRIVING" 출력
        else if (mode == 2) // unloading 상태이면
            LCD_string(0x80, (uint8_t*)"UNLOADING   "); // lcd에 "UNLADING" 출력

        OSTimeDlyHMSM(0, 0, 0, 200); // 200ms 대기. 다른 작업들이 실행될 수 있게 CPU 양보
    }
}

void Task7(void* data) // DRIVING 중일 때
{
    INT8U  err; // uC/OS-II 함수 호출 후 에러 코드 저장을 위한 변수.
    data = data; // 매개변수 사용 방지 경고 제거.
    err = err;
    char key = 0; // 버튼을 위한 변수 
    int obstacle = 0; // 장애물이 있는지 상태를 저장하는 변수
    int *arrive; // 원점에 복귀했는지 목적지에 도착했는지 저장하는 변수
   
    for (;;) {

        arrive = (int*)OSMboxPend(Tx3Mbox, 10, &err); // Task4로부터 메시지 수신.

        if ((obstacle == 0) && (*arrive == 1) && (mode == 1)) // 장애물이 없고 driving 과정 중 arrive가 1이 되면 unloading 상태가 됨
        {
            mode = 2; // mode값에 변화를 주면서 상태를 변경
            LED_OFF(1); // 상태에 따른 LED 꺼짐
        }
        else if ((obstacle == 0) && (*arrive == 0) && (mode == 1)) // 장애물이 없고 driving 과정 중 arrive가 0이 되면 loading 상태가 됨
        {
            mode = 0; // mode값에 변화를 주면서 상태를 변경
            LED_OFF(1); // 상태에 따른 LED 꺼짐
        }

        if (KeyHit()) {
            key = KeyGetKey(0); // 누른 버튼 기억
       
            if ((obstacle == 0) && (key == 3) && (mode == 1)) // driving 과정 중 장애물이 없을 때 3번 버튼을 누르면
            {
                obstacle = 1; // 장애물이 발생
                LED_TOGGLE(3); // led 3이 토글
                GPIO_SetBits(GPIOD, GPIO_Pin_15); // 부저 울림
                LCD_string(0xc0, (uint8_t*)"STOP      "); // lcd에 "UNLADING" 출력
               
            }
            else if ((obstacle == 1) && (key == 3) && (mode == 1)) // 장애물이 생겼을 때 다시 3번 버튼을 누르면
            {
                obstacle = 0; // 장애물이 없어짐
                LED_OFF(3); // led 3 off
                GPIO_ResetBits(GPIOD, GPIO_Pin_15); // 부저 끔
                LCD_string(0xc0, (uint8_t*)"    "); // lcd에 "UNLADING" 출력
            }
        }
        OSTimeDlyHMSM(0, 0, 0, 200);            /* Wait 200 ms                */
    }
}
void Delay(void)
{
    uint16_t nTime = 0x0000;

    for (nTime = 0; nTime < 0x0FFF; nTime++)
    {
    }
}