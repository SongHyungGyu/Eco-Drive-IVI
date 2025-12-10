/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "app_touchgfx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include "stm32h735g_discovery_ospi.h"
#include "stm32h7xx_hal_ospi.h"
#include "ft5336.h"
#include <stdio.h>
#include "stm32h735g_discovery_ts.h"
#include "gps.h"
#include "screen_sync.h"
#include <math.h>
#include <stdbool.h>
#include "predict.h"

#ifdef __cplusplus
extern "C" {
#endif

struct FrontendApplication;  // 전방 선언 (C에서는 struct 필요)
struct FrontendApplication* touchgfx_getInstance(void);

#ifdef __cplusplus
}
#endif

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

CRC_HandleTypeDef hcrc;

DMA2D_HandleTypeDef hdma2d;

FDCAN_HandleTypeDef hfdcan1;

I2C_HandleTypeDef hi2c4;

LTDC_HandleTypeDef hltdc;

OSPI_HandleTypeDef hospi1;
OSPI_HandleTypeDef hospi2;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart3;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for TouchGFXTask */
osThreadId_t TouchGFXTaskHandle;
const osThreadAttr_t TouchGFXTask_attributes = {
  .name = "TouchGFXTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for GuiWriteTask */
osThreadId_t GuiWriteTaskHandle;
const osThreadAttr_t GuiWriteTask_attributes = {
  .name = "GuiWriteTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */

osThreadId_t RPMTaskHandle;
const osThreadAttr_t RPMTask_attributes = {
  .name = "RPM Task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t SPEEDTaskHandle;
const osThreadAttr_t SPEEDTask_attributes = {
  .name = "SPEED Task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t FUELTaskHandle;
const osThreadAttr_t FUELTask_attributes = {
  .name = "FUEL Task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t LOGGERTaskHandle;
const osThreadAttr_t LOGGERTask_attributes = {
  .name = "LOGGER Task",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_OCTOSPI2_Init(void);
static void MX_OCTOSPI1_Init(void);
static void MX_DMA2D_Init(void);
static void MX_LTDC_Init(void);
static void MX_CRC_Init(void);
static void MX_I2C4_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_FDCAN1_Init(void);
void StartDefaultTask(void *argument);
extern void TouchGFX_Task(void *argument);
void GuiWrite(void *argument);

/* USER CODE BEGIN PFP */
extern void Model_setVehicleSpeed(uint8_t speed);
extern void Model_setVehicleFuel(uint8_t fuel);
extern void Model_setVehicleTotalFuel(uint8_t total_fuel);
extern void Model_setVehicleRpm(uint16_t rpm);
extern void Model_setVehicleTop(uint32_t t_op);
extern void Model_setVehicleDop(uint8_t d_op);
extern void Model_setVehicleFdop(uint8_t fd_op);
extern void Model_setVehicleAvgFuel(uint8_t avg_fuel);
extern void Model_setVehicleFavgFuel(uint8_t favg_fuel);
extern void Model_setVehicleDriveMode(uint8_t drive_mode);
extern void Model_setVehiclePoDist(uint16_t po_dist);
extern void Model_setVehiclePoTime(uint8_t po_time);
extern void Model_setVehiclePoint(uint16_t point);
extern void Model_setVehicleRealPoint(uint8_t real_point);

extern void Model_setVehicleOpHour(uint8_t op_hour);
extern void Model_setVehicleOpMinute(uint8_t op_minute);
extern void Model_setVehicleOpSecond(uint8_t Op_second);

void StartRPMTask(void *argument);
void StartSPEEDTask(void *argument);
void StartFUELTask(void *argument);
void StartLOGGERTask(void *argument);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
extern GPS_t GPS;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart == &huart1)
  {
    GPS_UART_CallBack();
  }
}

FDCAN_TxHeaderTypeDef TxHeader_RPM;
FDCAN_TxHeaderTypeDef TxHeader_SPEED;
FDCAN_TxHeaderTypeDef TxHeader_FUEL;
FDCAN_RxHeaderTypeDef RxHeader;
uint8_t               TxData_RPM[8]={0x02, 0x01, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t               TxData_SPEED[8]={0x02, 0x01, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t               TxData_FUEL[8]={0x02, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00};
uint8_t               RxData[8];
uint8_t               RxData_RPM[8];
uint8_t               RxData_SPEED[8];
uint8_t               RxData_FUEL[8];


uint16_t raw_rpm;
uint16_t raw_maf;
uint8_t maf;

float speed_mps;
float prev_speed_mps = -1.0f;
float dv;
float raw_accel;
float alpha = 0.3f;
float dt = 0.1f;
float accel_threshold = 4.9f;

uint8_t init_speed;
uint32_t init_tick;
uint32_t last_tick;
uint8_t flag = 0;
float accumulated_fuel = 0.0f;
float real_point_f = 0.0f;
float fuel_distance_accum= 0.0f;
float distance_accum = 0.0f;
float total_fuel_f = 0.0f;  // L 단위
float avg_fuel_f = 0.0f;

volatile uint8_t speed;
volatile uint16_t rpm;
volatile float fuel_f;
volatile float filtered_accel = 0.0f;

uint8_t fuel = 0;
uint16_t raw_rpm;
uint8_t total_fuel; // 전체 연료 소모량
uint32_t t_op; // 이동 시간
uint8_t d_op; // 이동 거리 정수부
uint8_t fd_op; // 이동 거리 실수부
uint8_t avg_fuel; // 전체 연비 정수부
uint8_t favg_fuel; // 전체 연비 실수부
uint8_t drive_mode = 0b00; // 주행 모드
uint16_t po_dist; // 관성주행 가능 거리
uint8_t po_time; // 관성주행 가능 시간
uint16_t point = 0; // 과소비된 연료
uint8_t real_point = 0; //포인트 점수

//처음 시간
uint8_t init_hour;    // 시
uint8_t init_minute;  // 분
uint8_t init_second;  // 초

// 걸린 시간
uint8_t op_hour;    // 시
uint8_t op_minute;  // 분
uint8_t op_second;  // 초

// 현재 시간은 GPS 구조체에 있음

bool time_check = false;

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
  if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
  {
    if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
    {
    Error_Handler();
    }

    switch (RxData[2])  // 데이터를 구분하는 기준 바이트
        {
          case 0x0C:  // RPM
            memcpy(RxData_RPM, RxData, 8);
            break;

          case 0x0D:  // SPEED
            memcpy(RxData_SPEED, RxData, 8);
            break;

          case 0x10:  // FUEL_RATE
            memcpy(RxData_FUEL, RxData, 8);
            break;

          default:
            // 알 수 없는 데이터 유형
            break;
        }

    //if (HAL_FDCAN_ActivateNotification(hfdcan, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
    //{
      //Error_Handler();
    //}
  }
}

void StartSPEEDTask(void *argument)
{
  for(;;)
  {
    speed = RxData_SPEED[3];  // 속도는 1바이트
    speed_mps = speed / 3.6f;
    if (prev_speed_mps >= 0.0f)
    {
      dv = speed_mps - prev_speed_mps;
      raw_accel = dv/dt;                  // dt = 0.1초 고정
      filtered_accel = alpha * raw_accel + (1.0f - alpha) * filtered_accel;
    }
    prev_speed_mps = speed_mps;

    if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader_SPEED, TxData_SPEED)!= HAL_OK)
        {
         Error_Handler();
        }

    osDelay(100);
  }
}

void StartRPMTask(void *argument)
{
  for(;;)
  {
    osDelay(33);
    raw_rpm = (RxData_RPM[3] << 8) | RxData_RPM[4];
    rpm = raw_rpm / 4;  // 정수 나눗셈

    if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader_RPM, TxData_RPM)!= HAL_OK)
        {
         Error_Handler();
        }

    osDelay(100);
  }
}

void StartFUELTask(void *argument)
{
  const float AFR = 14.7f;         // 공기-연료비 (Gasoline 기준)
  const float rho = 745.0f;        // 연료 밀도 (g/L)
  const float factor = 3600.0f / (AFR * rho);  // 연산 상수 미리 계산
  osDelay(66);
  for(;;)
  {
    raw_maf = (RxData_FUEL[3] << 8) | RxData_FUEL[4];
    maf = raw_maf / 100;
    fuel_f = maf * factor; //단위: L/h
    fuel = (uint8_t)(fuel_f);
   // printf("Fuel: %d L/h \r\n", fuel);

    if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader_FUEL, TxData_FUEL)!= HAL_OK)
        {
         Error_Handler();
        }

    osDelay(100);
  }
}

void StartLOGGERTask(void *argument)
{
  float accel_copy, fuel_copy;
  uint16_t speed_copy, rpm_copy;
  uint32_t tick_copy;
  for (;;)
  {
    taskENTER_CRITICAL();  // 임계영역 진입

    tick_copy  = osKernelGetTickCount(); //tick_freq==1000 => 1tick == 1ms
    speed_copy = speed;
    accel_copy = filtered_accel;
    rpm_copy   = rpm;
    fuel_copy  = fuel_f;

    taskEXIT_CRITICAL();   // 임계영역 종료

    //printf("tick: %lu\t time: %f\t speed: %d\t accel: %.2f\t rpm: %d\t fuel: %.3f\t long: %.6f\t lati: %.6f\r\n",
               //tick_copy, GPS.utc_time, speed_copy, accel_copy, rpm_copy, fuel_copy, GPS.dec_longitude, GPS.dec_latitude);

    //drive_mode=0b01;
    float speed_mps_local = speed_copy / 3.6f;      // km/h → m/s
    if (drive_mode == 0b01)
    {
        if (flag == 0)
        {
            init_speed = speed_copy;  // 최초 진입 시 1회만 저장
            init_tick = tick_copy;
            flag = 1;                 // 이후에는 다시 저장되지 않음
        }

        //po_time = (uint8_t)(simulate_until_threshold(init_speed, &po_dist));
        po_time = 31;
        po_dist = 426;
        fuel_distance_accum += speed_mps_local * dt;
        printf("Tick: %ld\t SPEED: %d\t Fuel_Distance: %.2f\t Accel: %.2f\t Fuel: %.2f\r\n",tick_copy, speed_copy, fuel_distance_accum, accel_copy, fuel_copy);
        float threshold_speed = init_speed * 0.9f;
        if (speed_copy < threshold_speed)
        {
            drive_mode = (drive_mode & 0b10);  // 관성 종료
            last_tick = tick_copy;
            printf("Init tick: %ld, Last Tick: %ld\r\n", init_tick, last_tick);
            flag = 0;  // 관성 종료 후 다시 초기화 가능하도록 설정
        }
    }

    if (accel_copy > 1.0f) {
      drive_mode=(drive_mode|0b10);
            }
    else if (accel_copy < -1.0f) {
      drive_mode=(drive_mode|0b10);
            }
    else
      drive_mode=(drive_mode&0b01);

    if (fuel_copy > 9.0f) {
      accumulated_fuel += ((fuel_copy-5.0f)*1000.0f/3600.f)*dt;
      point = (uint16_t)(accumulated_fuel);
    }


    distance_accum += speed_mps_local * dt;
    //printf("Distance: %.2f\r\n", distance_accum);
    d_op = (uint8_t)(distance_accum / 1000);
    fd_op = (uint8_t)(((distance_accum / 100) - (d_op * 10)));

    //t_op = (uint32_t)(tick_copy/1000);

    total_fuel_f += (fuel_copy / 3600) * dt;
    total_fuel = (uint8_t)(total_fuel_f);
    //printf("Total Fuel: %.2f\r\n", total_fuel_f);
    if (total_fuel_f > 0.01f) {
        avg_fuel_f =((distance_accum / 1000) / total_fuel_f);
        //printf("Average Fuel: %.2f\r\n", avg_fuel_f);
        avg_fuel = (uint8_t)(avg_fuel_f);  // [km/L]
        favg_fuel = (uint8_t)((avg_fuel_f - avg_fuel) * 10);

    } else {
        avg_fuel = 0;
    }

    if (accel_copy >= 1.0f && rpm_copy >= 2500 && fuel_copy >= 15.0f) {
        // 매우 비효율적 구간
      real_point_f -= 10*0.1;
      real_point = (uint8_t)(real_point_f);
            }
    else if (accel_copy >= 0.8f && rpm_copy >= 2200 && fuel_copy >= 10.0f) {
        // 비효율적 구간
      real_point_f -= 3*0.1;
      real_point = (uint8_t)(real_point_f);
            }
    else if (accel_copy >= 0.6f && rpm_copy >= 2000 && fuel_copy >= 7.0f) {
        // 주의 구간
      real_point_f -= 1*0.1;
      real_point = (uint8_t)(real_point_f);
            }
    else if(speed_copy > 10) {
        // 효율적 주행
      real_point_f += 1*0.1;
      real_point = (uint8_t)(real_point_f);
            }
    osDelay(100);

  }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_OCTOSPI2_Init();
  MX_OCTOSPI1_Init();
  MX_DMA2D_Init();
  MX_LTDC_Init();
  MX_CRC_Init();
  MX_I2C4_Init();
  MX_USART1_UART_Init();
  MX_FDCAN1_Init();
  MX_TouchGFX_Init();
  /* Call PreOsInit function */
  MX_TouchGFX_PreOSInit();
  /* USER CODE BEGIN 2 */
  GPS_Init();

  if(HAL_FDCAN_Start(&hfdcan1)!= HAL_OK)
      {
        Error_Handler();
      }

  // Activate the notification for new data in FIFO0 for FDCAN1
  if (HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
  {
    Error_Handler();
  }

  TxHeader_RPM.Identifier = 0x7DF;
  TxHeader_RPM.IdType = FDCAN_STANDARD_ID;
  TxHeader_RPM.TxFrameType = FDCAN_DATA_FRAME;
  TxHeader_RPM.DataLength = FDCAN_DLC_BYTES_8;
  TxHeader_RPM.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  TxHeader_RPM.BitRateSwitch = FDCAN_BRS_OFF;
  TxHeader_RPM.FDFormat = FDCAN_CLASSIC_CAN;
  TxHeader_RPM.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
  TxHeader_RPM.MessageMarker = 0;

  TxHeader_SPEED.Identifier = 0x7DF;
  TxHeader_SPEED.IdType = FDCAN_STANDARD_ID;
  TxHeader_SPEED.TxFrameType = FDCAN_DATA_FRAME;
  TxHeader_SPEED.DataLength = FDCAN_DLC_BYTES_8;
  TxHeader_SPEED.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  TxHeader_SPEED.BitRateSwitch = FDCAN_BRS_OFF;
  TxHeader_SPEED.FDFormat = FDCAN_CLASSIC_CAN;
  TxHeader_SPEED.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
  TxHeader_SPEED.MessageMarker = 0;

  TxHeader_FUEL.Identifier = 0x7DF;
  TxHeader_FUEL.IdType = FDCAN_STANDARD_ID;
  TxHeader_FUEL.TxFrameType = FDCAN_DATA_FRAME;
  TxHeader_FUEL.DataLength = FDCAN_DLC_BYTES_8;
  TxHeader_FUEL.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  TxHeader_FUEL.BitRateSwitch = FDCAN_BRS_OFF;
  TxHeader_FUEL.FDFormat = FDCAN_CLASSIC_CAN;
  TxHeader_FUEL.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
  TxHeader_FUEL.MessageMarker = 0;


  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of TouchGFXTask */
  TouchGFXTaskHandle = osThreadNew(TouchGFX_Task, NULL, &TouchGFXTask_attributes);

  /* creation of GuiWriteTask */
  GuiWriteTaskHandle = osThreadNew(GuiWrite, NULL, &GuiWriteTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */


  SPEEDTaskHandle = osThreadNew(StartSPEEDTask, NULL, &SPEEDTask_attributes);
  RPMTaskHandle = osThreadNew(StartRPMTask, NULL, &RPMTask_attributes);
  FUELTaskHandle = osThreadNew(StartFUELTask, NULL, &FUELTask_attributes);
  LOGGERTaskHandle = osThreadNew(StartLOGGERTask, NULL, &LOGGERTask_attributes);
  if (LOGGERTaskHandle == NULL)
    printf("LOGGER Task creation failed!\r\n");
  else
    printf("LOGGER Task creation successed!\r\n");
  if (FUELTaskHandle == NULL)
    printf("FUEL Task creation failed!\r\n");
  else
    printf("FUEL Task creation successed!\r\n");


  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 48;
  RCC_OscInitStruct.PLL.PLLP = 1;
  RCC_OscInitStruct.PLL.PLLQ = 5;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_OSPI;
  PeriphClkInitStruct.PLL2.PLL2M = 2;
  PeriphClkInitStruct.PLL2.PLL2N = 16;
  PeriphClkInitStruct.PLL2.PLL2P = 2;
  PeriphClkInitStruct.PLL2.PLL2Q = 2;
  PeriphClkInitStruct.PLL2.PLL2R = 2;
  PeriphClkInitStruct.PLL2.PLL2RGE = RCC_PLL2VCIRANGE_3;
  PeriphClkInitStruct.PLL2.PLL2VCOSEL = RCC_PLL2VCOWIDE;
  PeriphClkInitStruct.PLL2.PLL2FRACN = 0;
  PeriphClkInitStruct.OspiClockSelection = RCC_OSPICLKSOURCE_PLL2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief CRC Initialization Function
  * @param None
  * @retval None
  */
static void MX_CRC_Init(void)
{

  /* USER CODE BEGIN CRC_Init 0 */

  /* USER CODE END CRC_Init 0 */

  /* USER CODE BEGIN CRC_Init 1 */

  /* USER CODE END CRC_Init 1 */
  hcrc.Instance = CRC;
  hcrc.Init.DefaultPolynomialUse = DEFAULT_POLYNOMIAL_ENABLE;
  hcrc.Init.DefaultInitValueUse = DEFAULT_INIT_VALUE_ENABLE;
  hcrc.Init.InputDataInversionMode = CRC_INPUTDATA_INVERSION_NONE;
  hcrc.Init.OutputDataInversionMode = CRC_OUTPUTDATA_INVERSION_DISABLE;
  hcrc.InputDataFormat = CRC_INPUTDATA_FORMAT_BYTES;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CRC_Init 2 */

  /* USER CODE END CRC_Init 2 */

}

/**
  * @brief DMA2D Initialization Function
  * @param None
  * @retval None
  */
static void MX_DMA2D_Init(void)
{

  /* USER CODE BEGIN DMA2D_Init 0 */

  /* USER CODE END DMA2D_Init 0 */

  /* USER CODE BEGIN DMA2D_Init 1 */

  /* USER CODE END DMA2D_Init 1 */
  hdma2d.Instance = DMA2D;
  hdma2d.Init.Mode = DMA2D_R2M;
  hdma2d.Init.ColorMode = DMA2D_OUTPUT_RGB888;
  hdma2d.Init.OutputOffset = 0;
  if (HAL_DMA2D_Init(&hdma2d) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DMA2D_Init 2 */

  /* USER CODE END DMA2D_Init 2 */

}

/**
  * @brief FDCAN1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_FDCAN1_Init(void)
{

  /* USER CODE BEGIN FDCAN1_Init 0 */

  /* USER CODE END FDCAN1_Init 0 */

  /* USER CODE BEGIN FDCAN1_Init 1 */

  /* USER CODE END FDCAN1_Init 1 */
  hfdcan1.Instance = FDCAN1;
  hfdcan1.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
  hfdcan1.Init.Mode = FDCAN_MODE_NORMAL;
  hfdcan1.Init.AutoRetransmission = ENABLE;
  hfdcan1.Init.TransmitPause = DISABLE;
  hfdcan1.Init.ProtocolException = DISABLE;
  hfdcan1.Init.NominalPrescaler = 6;
  hfdcan1.Init.NominalSyncJumpWidth = 1;
  hfdcan1.Init.NominalTimeSeg1 = 13;
  hfdcan1.Init.NominalTimeSeg2 = 2;
  hfdcan1.Init.DataPrescaler = 1;
  hfdcan1.Init.DataSyncJumpWidth = 1;
  hfdcan1.Init.DataTimeSeg1 = 1;
  hfdcan1.Init.DataTimeSeg2 = 1;
  hfdcan1.Init.MessageRAMOffset = 0;
  hfdcan1.Init.StdFiltersNbr = 1;
  hfdcan1.Init.ExtFiltersNbr = 0;
  hfdcan1.Init.RxFifo0ElmtsNbr = 1;
  hfdcan1.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;
  hfdcan1.Init.RxFifo1ElmtsNbr = 0;
  hfdcan1.Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_8;
  hfdcan1.Init.RxBuffersNbr = 0;
  hfdcan1.Init.RxBufferSize = FDCAN_DATA_BYTES_8;
  hfdcan1.Init.TxEventsNbr = 0;
  hfdcan1.Init.TxBuffersNbr = 0;
  hfdcan1.Init.TxFifoQueueElmtsNbr = 3;
  hfdcan1.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  hfdcan1.Init.TxElmtSize = FDCAN_DATA_BYTES_8;
  if (HAL_FDCAN_Init(&hfdcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN FDCAN1_Init 2 */
  /*
  FDCAN_FilterTypeDef sFilterConfig1;

    sFilterConfig1.IdType = FDCAN_STANDARD_ID;
    sFilterConfig1.FilterIndex = 0;
    sFilterConfig1.FilterType = FDCAN_FILTER_MASK;
    sFilterConfig1.FilterConfig = FDCAN_FILTER_TO_RXFIFO0; //FDCAN_FILTER_DISABLE;
    sFilterConfig1.FilterID1 = 0x7FF;
    sFilterConfig1.FilterID2 = 0x7FF;
    sFilterConfig1.RxBufferIndex = 0;
    if (HAL_FDCAN_ConfigFilter(&hfdcan1, &sFilterConfig1) != HAL_OK)
    {
      // Filter configuration Error
      Error_Handler();
    }
    */
  /* USER CODE END FDCAN1_Init 2 */

}

/**
  * @brief I2C4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C4_Init(void)
{

  /* USER CODE BEGIN I2C4_Init 0 */

  /* USER CODE END I2C4_Init 0 */

  /* USER CODE BEGIN I2C4_Init 1 */

  /* USER CODE END I2C4_Init 1 */
  hi2c4.Instance = I2C4;
  hi2c4.Init.Timing = 0x00B03FDB;
  hi2c4.Init.OwnAddress1 = 0;
  hi2c4.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c4.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c4.Init.OwnAddress2 = 0;
  hi2c4.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c4.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c4.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c4) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c4, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c4, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C4_Init 2 */

  /* USER CODE END I2C4_Init 2 */

}

/**
  * @brief LTDC Initialization Function
  * @param None
  * @retval None
  */
static void MX_LTDC_Init(void)
{

  /* USER CODE BEGIN LTDC_Init 0 */

  /* USER CODE END LTDC_Init 0 */

  LTDC_LayerCfgTypeDef pLayerCfg = {0};

  /* USER CODE BEGIN LTDC_Init 1 */

  /* USER CODE END LTDC_Init 1 */
  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AL;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
  hltdc.Init.HorizontalSync = 40;
  hltdc.Init.VerticalSync = 9;
  hltdc.Init.AccumulatedHBP = 53;
  hltdc.Init.AccumulatedVBP = 11;
  hltdc.Init.AccumulatedActiveW = 533;
  hltdc.Init.AccumulatedActiveH = 283;
  hltdc.Init.TotalWidth = 565;
  hltdc.Init.TotalHeigh = 285;
  hltdc.Init.Backcolor.Blue = 0;
  hltdc.Init.Backcolor.Green = 0;
  hltdc.Init.Backcolor.Red = 0;
  if (HAL_LTDC_Init(&hltdc) != HAL_OK)
  {
    Error_Handler();
  }
  pLayerCfg.WindowX0 = 0;
  pLayerCfg.WindowX1 = 480;
  pLayerCfg.WindowY0 = 0;
  pLayerCfg.WindowY1 = 272;
  pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_RGB888;
  pLayerCfg.Alpha = 255;
  pLayerCfg.Alpha0 = 0;
  pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
  pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
  pLayerCfg.FBStartAdress = 0x70000000;
  pLayerCfg.ImageWidth = 480;
  pLayerCfg.ImageHeight = 272;
  pLayerCfg.Backcolor.Blue = 0;
  pLayerCfg.Backcolor.Green = 0;
  pLayerCfg.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LTDC_Init 2 */

  /* USER CODE END LTDC_Init 2 */

}

/**
  * @brief OCTOSPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_OCTOSPI1_Init(void)
{

  /* USER CODE BEGIN OCTOSPI1_Init 0 */

  BSP_OSPI_NOR_Init_t ospi_nor_int;

  /* USER CODE END OCTOSPI1_Init 0 */

  OSPIM_CfgTypeDef sOspiManagerCfg = {0};

  /* USER CODE BEGIN OCTOSPI1_Init 1 */

  /* USER CODE END OCTOSPI1_Init 1 */
  /* OCTOSPI1 parameter configuration*/
  hospi1.Instance = OCTOSPI1;
  hospi1.Init.FifoThreshold = 4;
  hospi1.Init.DualQuad = HAL_OSPI_DUALQUAD_DISABLE;
  hospi1.Init.MemoryType = HAL_OSPI_MEMTYPE_MACRONIX;
  hospi1.Init.DeviceSize = 32;
  hospi1.Init.ChipSelectHighTime = 2;
  hospi1.Init.FreeRunningClock = HAL_OSPI_FREERUNCLK_DISABLE;
  hospi1.Init.ClockMode = HAL_OSPI_CLOCK_MODE_0;
  hospi1.Init.WrapSize = HAL_OSPI_WRAP_NOT_SUPPORTED;
  hospi1.Init.ClockPrescaler = 2;
  hospi1.Init.SampleShifting = HAL_OSPI_SAMPLE_SHIFTING_NONE;
  hospi1.Init.DelayHoldQuarterCycle = HAL_OSPI_DHQC_DISABLE;
  hospi1.Init.ChipSelectBoundary = 0;
  hospi1.Init.DelayBlockBypass = HAL_OSPI_DELAY_BLOCK_BYPASSED;
  hospi1.Init.MaxTran = 0;
  hospi1.Init.Refresh = 0;
  if (HAL_OSPI_Init(&hospi1) != HAL_OK)
  {
    Error_Handler();
  }
  sOspiManagerCfg.ClkPort = 1;
  sOspiManagerCfg.DQSPort = 1;
  sOspiManagerCfg.NCSPort = 1;
  sOspiManagerCfg.IOLowPort = HAL_OSPIM_IOPORT_1_LOW;
  sOspiManagerCfg.IOHighPort = HAL_OSPIM_IOPORT_1_HIGH;
  if (HAL_OSPIM_Config(&hospi1, &sOspiManagerCfg, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN OCTOSPI1_Init 2 */

  HAL_OSPI_DeInit(&hospi1);
  ospi_nor_int.InterfaceMode = BSP_OSPI_NOR_OPI_MODE;
  ospi_nor_int.TransferRate  = BSP_OSPI_NOR_DTR_TRANSFER;
  BSP_OSPI_NOR_DeInit(0);
  if(BSP_OSPI_NOR_Init(0, &ospi_nor_int) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }
  if(BSP_OSPI_NOR_EnableMemoryMappedMode(0) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }

  /* USER CODE END OCTOSPI1_Init 2 */

}

/**
  * @brief OCTOSPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_OCTOSPI2_Init(void)
{

  /* USER CODE BEGIN OCTOSPI2_Init 0 */

  // BSP_OSPI_RAM_Init_t ospi_ram_init;

  /* USER CODE END OCTOSPI2_Init 0 */

  OSPIM_CfgTypeDef sOspiManagerCfg = {0};
  OSPI_HyperbusCfgTypeDef sHyperBusCfg = {0};

  /* USER CODE BEGIN OCTOSPI2_Init 1 */

  OSPI_HyperbusCmdTypeDef sCommand = {0};
  OSPI_MemoryMappedTypeDef sMemMappedCfg = {0};

  /* USER CODE END OCTOSPI2_Init 1 */
  /* OCTOSPI2 parameter configuration*/
  hospi2.Instance = OCTOSPI2;
  hospi2.Init.FifoThreshold = 4;
  hospi2.Init.DualQuad = HAL_OSPI_DUALQUAD_DISABLE;
  hospi2.Init.MemoryType = HAL_OSPI_MEMTYPE_HYPERBUS;
  hospi2.Init.DeviceSize = 24;
  hospi2.Init.ChipSelectHighTime = 4;
  hospi2.Init.FreeRunningClock = HAL_OSPI_FREERUNCLK_DISABLE;
  hospi2.Init.ClockMode = HAL_OSPI_CLOCK_MODE_0;
  hospi2.Init.WrapSize = HAL_OSPI_WRAP_NOT_SUPPORTED;
  hospi2.Init.ClockPrescaler = 2;
  hospi2.Init.SampleShifting = HAL_OSPI_SAMPLE_SHIFTING_NONE;
  hospi2.Init.DelayHoldQuarterCycle = HAL_OSPI_DHQC_ENABLE;
  hospi2.Init.ChipSelectBoundary = 23;
  hospi2.Init.DelayBlockBypass = HAL_OSPI_DELAY_BLOCK_USED;
  hospi2.Init.MaxTran = 0;
  hospi2.Init.Refresh = 400;
  if (HAL_OSPI_Init(&hospi2) != HAL_OK)
  {
    Error_Handler();
  }
  sOspiManagerCfg.ClkPort = 2;
  sOspiManagerCfg.DQSPort = 2;
  sOspiManagerCfg.NCSPort = 2;
  sOspiManagerCfg.IOLowPort = HAL_OSPIM_IOPORT_2_LOW;
  sOspiManagerCfg.IOHighPort = HAL_OSPIM_IOPORT_2_HIGH;
  if (HAL_OSPIM_Config(&hospi2, &sOspiManagerCfg, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
  sHyperBusCfg.RWRecoveryTime = 3;
  sHyperBusCfg.AccessTime = 6;
  sHyperBusCfg.WriteZeroLatency = HAL_OSPI_LATENCY_ON_WRITE;
  sHyperBusCfg.LatencyMode = HAL_OSPI_FIXED_LATENCY;
  if (HAL_OSPI_HyperbusCfg(&hospi2, &sHyperBusCfg, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN OCTOSPI2_Init 2 */

  sCommand.AddressSpace = HAL_OSPI_MEMORY_ADDRESS_SPACE;
  sCommand.AddressSize  = HAL_OSPI_ADDRESS_32_BITS;
  sCommand.DQSMode      = HAL_OSPI_DQS_ENABLE;
  sCommand.Address      = 0;
  sCommand.NbData       = 1;

  if (HAL_OSPI_HyperbusCmd(&hospi2, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  sMemMappedCfg.TimeOutActivation = HAL_OSPI_TIMEOUT_COUNTER_DISABLE;

  if (HAL_OSPI_MemoryMapped(&hospi2, &sMemMappedCfg) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE END OCTOSPI2_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart3, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart3, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_BL_CTRL_GPIO_Port, LCD_BL_CTRL_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_DISP_GPIO_Port, LCD_DISP_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : LCD_BL_CTRL_Pin */
  GPIO_InitStruct.Pin = LCD_BL_CTRL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_BL_CTRL_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PG2 */
  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_DISP_Pin */
  GPIO_InitStruct.Pin = LCD_DISP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_DISP_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_RESET_Pin */
  GPIO_InitStruct.Pin = LCD_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

  /*AnalogSwitch Config */
  HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PC3, SYSCFG_SWITCH_PC3_CLOSE);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    /*uint8_t distancepoint= 0;
    if((abs(GPS.dec_longitude - ) < 1) & (abs(GPS.dec_latitude - ) < 1)){
      distancepoint = 1;
    }*/


    /*printf("UTM → Zone: %d%c | Easting: %.2f | Northing: %.2f\r\n",
           GPS.utm_zone, GPS.utm_hemisphere,
           GPS.utm_easting, GPS.utm_northing);*/

    osDelay(1000);

  }

  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_GuiWrite */
/**
* @brief Function implementing the GuiWriteTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_GuiWrite */
void GuiWrite(void *argument)
{
  /* USER CODE BEGIN GuiWrite */
  //float t = 0.0f;
  /* Infinite loop */
  for(;;)
  {
    // test 값
    /*
    float f_fuel = 10.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    fuel = (uint8_t)f_fuel;                   // float → uint8_t 변환

    float f_speed = 20.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    speed = (uint8_t)f_speed;                   // float → uint8_t 변환

    float f_total_fuel = 30.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    total_fuel = (uint8_t)f_total_fuel;                   // float → uint8_t 변환

    float f_rpm = 40.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    rpm = (uint16_t)f_rpm;                   // float → uint16_t 변환

    float f_t_op = 50.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    t_op = (uint8_t)f_t_op;                   // float → uint8_t 변환



    float f_avg_fuel = 70.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    avg_fuel = (uint8_t)f_avg_fuel;                   // float → uint8_t 변환

    float f_po_dist = 80.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    po_dist = (uint8_t)f_po_dist;                   // float → uint8_t 변환

    float f_po_time = 90.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    po_time = (uint8_t)f_po_time;                   // float → uint8_t 변환
     */
    /*
    float f_d_op = 60.0f + 10.0f * sinf(t);     // sin 파형으로 속도 생성
    d_op = (uint8_t)f_d_op;                   // float → uint8_t 변환
    */

    if(!((GPS.hour == 0) && (GPS.minute == 0) && (GPS.second == 0)) && (!time_check))
    {
      init_hour = GPS.hour;
      init_minute = GPS.minute;
      init_second = GPS.second;
      time_check = true;
    }


    if(time_check){
      if(init_hour <= GPS.hour)
      {
        op_hour = ((GPS.hour * 60 * 60 + GPS.minute * 60 + GPS.second) - (init_hour * 60 * 60 + init_minute * 60 + init_second)) / 60 / 60;
      }
      else
      {
        op_hour = ((GPS.hour * 60 * 60 + GPS.minute * 60 + GPS.second) + (24 * 60 * 60 - (init_hour * 60 * 60 + init_minute * 60 + init_second))) / 60 / 60;
      }
      if(init_minute <= GPS.minute)
      {
        op_minute = ((GPS.minute * 60 + GPS.second) - (init_minute * 60 + init_second)) / 60;
      }
      else
      {
        op_minute = ((GPS.minute * 60 + GPS.second) + (60 * 60 - (init_minute * 60 + init_second))) / 60;
      }
      if(init_second <= GPS.second)
      {
        op_second = GPS.second - init_second;
      }
      else
      {
        op_second = GPS.second + (60 - init_second);
      }
    }
    else
    {
      op_hour = 0;
      op_minute = 0;
      op_second = 0;
    }

    //float diff = sqrt((pow(GPS.utm_easting - 292946.5, 2) + pow(GPS.utm_northing - 4142800.0, 2)));

    if((pow(GPS.utm_easting - 292946.5, 2) + pow(GPS.utm_northing - 4142800.0, 2)) < pow(30, 2))
    {
      drive_mode = (drive_mode | 0b01);
      //printf("Now!\n");
    }

    //printf("time: %f\t long: %.6f\t lati: %.6f\r\n", GPS.utc_time, GPS.dec_longitude, GPS.dec_latitude);
    //printf("%f, %d\n", filtered_accel, point);
    //printf("time: %f\t east: %.6f\t north: %.6f\t diff: %.6f\r\n", GPS.utc_time, GPS.utm_easting, GPS.utm_northing, diff);
    //printf("fuel : %.6f\n", fuel_f);
    if (g_screen1_ready) {
      Model_setVehicleSpeed(speed);
      Model_setVehicleFuel(fuel);
      Model_setVehicleRpm(rpm);
      Model_setVehicleTop(t_op);
      Model_setVehicleDop(d_op);
      Model_setVehicleFdop(fd_op);
      Model_setVehicleAvgFuel(avg_fuel);
      Model_setVehicleFavgFuel(favg_fuel);
      Model_setVehicleOpHour(op_hour);
      Model_setVehicleOpMinute(op_minute);
      Model_setVehicleOpSecond(op_second);

      //t += 0.1f;
    }

    if (g_screen2_ready) {
      Model_setVehicleSpeed(speed);
      Model_setVehiclePoDist(po_dist);
      Model_setVehiclePoTime(po_time);
      Model_setVehicleDriveMode(drive_mode);
      Model_setVehicleRealPoint(real_point);

      //t += 0.1f;
    }

    if (g_screen3_ready) {
      Model_setVehicleFuel(fuel);
      Model_setVehicleTotalFuel(total_fuel);
      Model_setVehicleDriveMode(drive_mode);
      Model_setVehiclePoint(point);

      //t += 0.1f;

    }
    osDelay(100);
  }
  /* USER CODE END GuiWrite */
}

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x24000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
  MPU_InitStruct.SubRegionDisable = 0x0;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER1;
  MPU_InitStruct.BaseAddress = 0x70000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512MB;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER2;
  MPU_InitStruct.Size = MPU_REGION_SIZE_8MB;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER3;
  MPU_InitStruct.BaseAddress = 0x90000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512MB;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Number = MPU_REGION_NUMBER4;
  MPU_InitStruct.Size = MPU_REGION_SIZE_64MB;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
