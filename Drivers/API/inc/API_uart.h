//**********************************************************************************************************
//
// Tarea Individual RTOS II (CESE 2023)
// Titulo: Modulo API_uart (HEADER)
// Autor: F.D.M.
//
//**********************************************************************************************************

#ifndef API_INC_API_UART_H_
#define API_INC_API_UART_H_

#include <stdint.h>
#include <stdbool.h>


#define USARTx USART2				// Nombre de la USART utilizada
#define CHARACTERS_MAX 255			// Maxima cantidad de caracteres del buffer de recepcion UART
#define N_DATOS 4					// Maxima cantidad de caracteres del buffer oara realizar eco

typedef bool bool_t;

bool_t uartInit();												// Inicializa la UART
void uartSendString(uint8_t * pstring);							// Envia un string por UART
bool_t eventBufferFull();										// Detecta si se lleno el buffer de la UART


#endif /* API_INC_API_UART_H_ */
