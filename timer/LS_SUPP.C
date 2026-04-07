#include <dos.h>

#include "My_Lib.h"
#include "LS_Data.h"
#include "Ls_Mac.h"
#include "Hard_Def.h"

static void
OutPort(int No,unsigned char Val)
{
 outportb (No,Val);
}

static unsigned char
InPort (int No)
{
	return inportb (No);
}

int
LS_Init (word _Delay, word _Divisor)
{

 int Ok = 0;
 byte PresentReg;
 word Tmp;

 disable ();

 IRQState =InPort(i8259_IMR);
 OutPort  (i8259_IMR , IRQState & 0xC7);

 PresentReg = InPort (CARD_R_ID);

 PresentReg &= CARD_ID_BIT;

 if (! PresentReg)
	{
	 DisableInt (ADC_IRQ);
	 DisableInt (TMR_IRQ);

	 OutPort (CARD_R_MASK,0);

	 OutPort  ( ADC_R_INIT , ADC_INIT_VAL ) ;
	 InPort   ( ADC_R_DATA);

		Tmp = (_Delay << 8);
		Tmp |= ((_Delay >> 8) & 0x00ff);

		DelayADC = Tmp;

		Tmp = (_Divisor << 8);
		Tmp |= ((_Divisor >> 8) & 0x00ff);

		Divisor = Tmp;
		InitTmrInt ();

		SetTimer   (TMR_COMMAND,
								TMR_SET_0,
								TMR_CHN_0,
								0x01,                //1
								0x00);               //0

		 OutPort ( DC_R_INT , DC_CLR_I );
		 OutPort ( ADC_R_COM, 0x0F),

		 Ok = 1;
	}
 enable ();
 return Ok;
}

/*		SetBitPort

		Установить биты по заданной маске в регистре масок прерывания
*/
void
SetBitPort	(int	PortMask,byte BitMask)
{
 byte Tmp  =	InPort	( PortMask	);	  /* Tmp <- Текущее состояние */
			Tmp |=  BitMask					     ;    /* Установить нужные биты */
			OutPort	(PortMask,Tmp)			 ;    /* Вывести полученное */
}

/*		ClrBitPort

		Очистить биты по заданной маске в регистре масок прерывания
*/
void
ClrBitPort	(int	PortMask,byte BitMask)
{
 byte Tmp ;
			Tmp	=	InPort	(PortMask	); 		/* Tmp <- Текущее состояние */
			Tmp &=  BitMask					 ;    /* Установить нужные биты */
			OutPort	(PortMask,Tmp)	 ;    /* Вывести полученное */
}


/*		ClearIRQ

		Подготовка к выдаче следующего прерывания
*/
void
ClearIRQ	(void)
{
	InPort	(0x228);		  /* Чтение порта А - снятие запроса IRQ*/
												/* Выдать специфический EOI TMR_IRQ   */
	OutPort (i8259_OCR, (SPC_EOI | TMR_IRQ));
}

/*	InitTmrInt
		Инициализация таймера для работы по прерываниям
*/
void
InitTmrInt	(void)
{
		OutPort  (0x22B, 0xb0); 	/*	Управляющее слово порта С:
																	режим - 1 (ассинхронный I/O)
																	порт А - ввод
																	порт С (РС4-РС7) - вывод
															 */
		OutPort		(0x22B,0x59);	  /* Установка РС4 в 1 - работа по
																прерываниям
															*/
		ClearIRQ	();							/* Очистить возможные прерывания*/
}


/*		SetTimer		CtrlReg, Mode, TmrReg, HighByte, LowByte

		Установка параметров канала таймера с адресом управляющего
		регистра CtrlReg в режим Mode и установка делителя по адресу
		TmrReg в значения LowByte, HighByte
		Портит регистры dx, al
*/
void
SetTimer		(int CtrlReg,byte Mode,int TmrReg,byte HighByte,byte LowByte)
{
		OutPort	(CtrlReg, Mode);
		OutPort  (TmrReg , LowByte);
		OutPort	(TmrReg,  HighByte);
}


/*	StartADC
		Запуск АЦП - запускается 0-й канал таймера, который по истечении
		задержки аппаратно запустит АЦП
*/
void
StartADC (void)
{
 union {
				word DelW;
				byte DelB[2];
			 } Del;

	Del.DelW = DelayADC;
	SetTimer  (TMR_COMMAND,TMR_SET_0,
						 TMR_CHN_0, Del.DelB[0],Del.DelB[1]);
}


void
EnableInt		(int IRQ_No )
{
	byte Tmp;
	 Tmp  = (0x01 << (6 - IRQ_No ));

	 IntMask |= Tmp;

	 OutPort	(	INT_MASK, IntMask );

	 Tmp = ~(0x01 << IRQ_No) ;

	 ClrBitPort	(i8259_IMR,Tmp);	/* Разpешить уpовень*/
}

/*	DisableInt
		Запpетить пpеpывания на плате и замаскиpовать i8259
*/
void
DisableInt	(int IRQ_No	) /* BitMask  - было */
{
	byte Tmp ;

	 Tmp = ~(0x01 << (6 - IRQ_No));
	 IntMask &= Tmp;
	 OutPort	( INT_MASK,IntMask);		/* Вывести полученное */

	 Tmp = (0x01 << IRQ_No);
	 SetBitPort	(i8259_IMR, Tmp);	/* Запpетить уpовень */
}


/*	Gen_IRQ5
		Генеpация запpоса на IRQ5
*/
void
Gen_IRQ5 (void)
{
	OutPort		(	DSKR_R_INT, DSKR_IRQ_VAL );
}



int
Start (void)
{
 union {
				word Wrd;
				byte Dc[2];
			 }Div;

 Div.Wrd = Divisor;

 if (! Started )
		{
			ClearIRQ ();              /* подготовиться к выдаче прерывания */

			InPort   ( ADC_R_DATA);
			EnableInt (ADC_IRQ);      /* размаскировать прерывания на плате для АЦП */
			EnableInt (TMR_IRQ);      /*                                    для таймера */

			SetTimer  (TMR_COMMAND,
								 TMR_SET_1,
								 TMR_CHN_1,
								 Div.Dc[0],
								 Div.Dc[1]);

			Started = 1;
		}
	return Started;
}

void
LS_Stop ()
{
 OutPort    (ADC_R_COM,0x00);       //  Сбросить порт коиммутации

 DisableInt (TMR_IRQ);              //   Запретить прерывания
 DisableInt (ADC_IRQ);              //
 DisableInt (DSKR_IRQ);             //

 OutPort    (i8259_IMR , IRQState); //   Восстановить IRQ 3,4,5

 Started     = 0;
}


uint
LS_GetDivisor (void)
{
 uint Ret = Divisor;
			Ret <<= 8;
			Ret |=  (Divisor >> 8);

 return Ret;
}

void
DisableADC()
{
	byte Tmp ;
	outportb	( INT_MASK,/*IntMask | 0x08*/0xff);		/* размаскировать прерывание
																						 по отриц. фронту сигнала */
}

void
EnableADC()
{
	byte Tmp ;
	outportb	( INT_MASK,IntMask & 0xf7);		/* размаскировать прерывание
																						 по отриц. фронту сигнала */
}
