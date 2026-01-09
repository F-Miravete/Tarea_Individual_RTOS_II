//**********************************************************************************************************
//
// Tarea Individual RTOS II (CESE 2023)
// Titulo: Modulo API_uart (SOURCE)
// Autor: F.D.M.
//
// El programa recibe datos por el puerto UART2. hasta
// Al alcanzar la cantidad de datos definida en la macro N_Datos se envia un eco del buffer lleno
//
//**********************************************************************************************************

#include "API_uart.h"
#include "main.h"
#include <stdlib.h>

UART_HandleTypeDef UartHandle;
static bool_t flagBufferFull = false;
static uint8_t rxBuff[CHARACTERS_MAX];
extern uint8_t rxData[CHARACTERS_MAX];
static uint8_t index;

static uint16_t sizeArray(uint8_t *pstring);

//**********************************************************************************************************
// Funcion : bool_t uartInit()
//			 Inicializa el USART2 de la placa NUCLEO-F401RE, devuelve true si la inicializacion fue exitosa
//
//	         - Word Length = 8 Bits data (BE CAREFUL : word lenght incluye al bit de paridad si este es seteado)
//	         - Stop Bit    = One Stop bit
//	         - Parity      = NONE parity
//	         - BaudRate    = 9600 baud
//	         - Hardware flow control disabled (RTS and CTS signals)
//**********************************************************************************************************
bool_t uartInit()
{
	  HAL_StatusTypeDef statusInitUart;
	  bool_t initUartRET;
	  uint8_t stringInit[] = "*** CONFIG Serial PORT 9600 8N1 ***\n\r";
	  UartHandle.Instance        = USARTx;
	  UartHandle.Init.BaudRate   = 9600;
	  UartHandle.Init.WordLength = UART_WORDLENGTH_8B;
	  UartHandle.Init.StopBits   = UART_STOPBITS_1;
	  UartHandle.Init.Parity     = UART_PARITY_NONE;
	  UartHandle.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
	  UartHandle.Init.Mode       = UART_MODE_TX_RX;
	  UartHandle.Init.OverSampling = UART_OVERSAMPLING_16;
	  statusInitUart = HAL_UART_Init(&UartHandle);
	  if (statusInitUart != HAL_OK)
	      initUartRET = false;
	  else
	  {
		  initUartRET = true;
		  if (HAL_UART_Transmit(&UartHandle, stringInit, (uint16_t)sizeof(stringInit), 0xFFFF) != HAL_OK)
		  	  initUartRET = false;
		  if (HAL_UART_Receive_IT(&UartHandle, rxBuff, 1) != HAL_OK)
			  initUartRET = false;
	  }
	  return initUartRET;
}

//**********************************************************************************************************
// Funcion : void uartSendString(uint8_t * pstring)
//			 Envia un string por la UART en forma completa.
//			 Recibe como parametro: - un puntero al string que se desea enviar.
//**********************************************************************************************************
void uartSendString(uint8_t *pstring)
{
	if (pstring != NULL)
	{
		if (HAL_UART_Transmit(&UartHandle, pstring, sizeArray(pstring), 0xFFFF) != HAL_OK)
			Error_Handler();
	}
	else Error_Handler();
}

//**********************************************************************************************************
// Funcion : uint16_t sizeArray(uint8_t *pstring).
//			 Devuelve la cantidad de elementos de un array que contiene un string
//			 Recibe como parametro: - un puntero al array
//**********************************************************************************************************
static uint16_t sizeArray(uint8_t *pstring)
{
	uint16_t size = 0;
	if (pstring != NULL)
	{
		while ((pstring[size] != '\0') && (size < CHARACTERS_MAX))
			size++;
	}
	else Error_Handler();
	return size;
}

//**********************************************************************************************************
// Funcion : bool_t eventBufferFull
//			 Devuelve verdadero si la USART recibio N_DATOS (buffer lleno)
//			 Recibe como parametro: -
//**********************************************************************************************************
bool_t eventBufferFull()
{
	bool_t flag = flagBufferFull;
	if (flag == true)
		flagBufferFull = false;
	return flag;
}

//**********************************************************************************************************
// Funcion : void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//			 Rutina de atencion cuando ingresa interrupcion
//			 Recibe como parametro: - un puntero a la instancia del puerto USART
//**********************************************************************************************************
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USARTx)
	{
		uint8_t charData = rxBuff[0];
		rxData[index++] = charData;
		// Guarda de seguridad para la variable index
		if(index >= CHARACTERS_MAX)
			index = 0;
		// -------------------------------------------------------------------------------------------------
		// Verifica si se completo el buffer de entrada de la UART con N_DATOS
		// -------------------------------------------------------------------------------------------------
		if(index >= N_DATOS)
		{
			flagBufferFull = true;
			index = 0;
		}
		HAL_UART_Receive_IT(&UartHandle, rxBuff, 1);
	}
}


