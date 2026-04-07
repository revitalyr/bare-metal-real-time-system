#define __HARD_DEF               0x01
#define EOI                      0x20
#define SPC_EOI                  0x60
#define i8259_OCR                0x20
#define i8259_IMR                0x21
#define CARD_R_ID                0x222
#define CARD_ID_BIT              0x40
#define CARD_R_MASK              0x230


#define i8259_MASK				(1 << TMR_IRQ)

#define INT_MASK					0x230		            /* Регистр маски прерываний на плате*/

#define MASK_TMR					1 << (6 - TMR_IRQ) /* Маска разрешения прерываний таймеpа*/
#define MASK_ADC					1 << (6 - ADC_IRQ)	/* Маска разрешения прерываний АЦП*/
#define MASK_DSKR					1 << (6 - DSKR_IRQ) /* Маска разрешения прерываний дискp.*/

#define MASK_CARD					MASK_TMR | MASK_ADC | MASK_DSKR


/* основные определения для ацп */
#define ADC_R_INIT               0x223 /*	Регистр инициализации АЦП*/
#define ADC_R_MODE               0x222 /* Регистр режима АЦП          */
#define ADC_R_DATA               0x221
#define ADC_R_COM                0x220 /*  Регистр доп. коммутации */
#define ADC_R_START			         0x23C /* Регистр запуска преобразования АЦП*/
#define ADC_IRQL                  3
#define ADC_IRQ                   3
#define ADC_VECT                 (ADC_IRQL + 8)
#define ADC_INIT_VAL             0x8A
#define ADC_READY			         	 0x80			/* Бит готовности АЦП */
#define QNT_CHNL				         8				/* Количество каналов АЦП*/


#define DIVISOR                  2000

#define DC_R_INT                 0x22B
#define DC_GEN_I                 0x0E
#define DC_CLR_I                 0x0F
#define DC_IRQ_ID                0x22A
#define DC_IRQ_BIT               0x0F
#define DC_IRQL                  5
#define DC_IRQ                   5
#define DC_VECT                  (DC_IRQL + 8)

#define BASE_FRQ                 2000000L

#define ADC_QNT                  8
#define DC_QNT                   16

/*		TMR_Def.h			Опpеделение констант для таймеpа */

#define TMR_IRQ			 			4					  /*	Уровень прерывания от таймера*/
#define TMR_VECT		 			8 + TMR_IRQ	/* Номер вектора прерывания от таймера*/

#define TMR_REG_0		0x00 				/* Режим 0*/
#define TMR_REG_1		0x02 				/* Режим 1*/
#define TMR_REG_2		0x04 				/* Режим 2*/
#define TMR_REG_3		0x06 				/* Режим 3*/
#define TMR_REG_4		0x08 				/* Режим 4*/
#define TMR_REG_5		0x0A 				/* Режим 5*/

#define TMR_GATE		 		 0x30 /* читать/писать младший/старший*/

#define TMR_NO_0		 		0x00	/* нулевой канал счетчика*/
#define TMR_NO_1		 		0x40 /*	первый канал счетчика*/
#define TMR_NO_2		 		0x80	/*	второй канал счетчика*/

#define TMR_SET_0		 			TMR_NO_0 |  TMR_GATE | TMR_REG_4
#define TMR_SET_1		 			TMR_NO_1 |  TMR_GATE | TMR_REG_2
#define TMR_SET_2		 			TMR_NO_2 |  TMR_GATE | TMR_REG_4

#define TMR_DIV2		 			2					/* Делитель второго канала - требователя*/
																		/* прерываний*/
#define TMR_COMMAND       0x227    	/* Командный регистр таймера*/
#define TMR_CHN_0         0x224    	/* Адрес нулевого канала таймера*/
#define TMR_CHN_1         0x225    	/* Адрес нулевого канала таймера*/
#define TMR_CHN_2         0x226    	/* Адрес нулевого канала таймера*/

/*		Dskr_def.asi		Объявления для дискpетного ввода/вывода*/

#define DSKR_IRQ						5					/* IRQ для дискpетных каналов*/

#define DSKR_R_ONE         0x0228     /* Адpес пеpвого поpта дискpетного ввода*/
#define DSKR_R_TWO         0x0228     /* Адpес втоpого поpта дискpетного ввода*/
#define DSKR_R_INT				 0x022B		  /* Регистp генеpации пpеpывания*/

#define DSKR_IRQ_VAL			 0x0E				/* Значение генеpации IRQ5*/
#define DSCR_CLR_VAL			 0x0F				/* Значение гашения IRQ5*/

#define DSKR_QNT			     16				  /* Количество дискpетных каналов*/