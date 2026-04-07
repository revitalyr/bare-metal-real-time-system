//		Main.hpp		Одноразовые объекты
//
//		Должен включаться в модуль, содержаций функцию main. Этот
//		модуль должен быть первым в проекте. Если опеределен __DEBUG
//		то по завершению программы выдается справка по оставшейся
//		памяти. Если, к тому же, определен __TIMED, то выдается время
//		выполнения программы.
//
#ifndef		__MAIN
	#define		__MAIN

	#include		"Defs.hpp"
	#include		<string.h>
	#include		"Libs.hpp"

//#pragma		option	-vi-				//	НЕ Расширение inline до кода

	#if			__CPU_TYPE > 0
		#include		<stdlib.h>

		static	void
		CheckCPU_Type (void)
		{
			if ( CPU_Type () < __CPU_TYPE )
			{
				::PutMsg ("Нужен процессор не ниже i80%c86.", __CPU_TYPE + '0');
				abort ();
			}
		}

		#pragma startup CheckCPU_Type 31
	#endif	__CPU_TYPE > 0

	#ifdef	__DEBUG

		#ifndef		__CONIO_H
			#include		<CONIO.h>
		#endif		__CONIO_H

		#ifndef		__ALLOC_H
			#include		<ALLOC.h>
		#endif		__ALLOC_H

		#ifndef		__DOS_H
			#include		<DOS.h>
		#endif		__DOS_H

		#if		defined (__TIMED) AND NOT defined (__TIMER)
			#include		"TIMER.hpp"
		#endif		__TIMED &	__TIMER

		inline BOOLEAN
		Out (char const *Str, void *)
		{
			::PutMsg ("\n\r%s", Str);	return TRUE;
		}

		class		clsMemoryChecker
		{
				word				Int0;
				void			*	Old61;

			#ifdef		__TIMED
				clsTimer 		Time;
			#endif

				static	BOOLEAN 		Check (void *)
				{
					return	(BOOLEAN) (::farheapcheck () >= 0);
				}
				static	void				UsrAbortMem (void *)
				{
					Out ("Press any key to continue or Esc for abort ...", NULL);

					if ( getch () != 27 )
					{
						DumpListAlloc__ ("Ошибка памяти", DMPM_MODNAME, Out, NULL);
					}
				}
				static	void interrupt	Hook61 ()
				{
					FatalError ("Влетели");
				}

			public:

				clsMemoryChecker ()
				{
					word			*	Null = NULL;
					void		 ** Ptr61 = (void **) MK_FP (0, 0x61 * 4);

					#ifdef		__TIMED
						Time.Start ();
					#endif

						ClrFlagMemD (FDM_CheckVA);
						Int0 = *Null;								*Null = 0x61CD;
						Old61 = *Ptr61;							*Ptr61 = (void *) Hook61;
						SetFlagMemD (FDM_CheckVA);
					::PutMsg ("\n══\x10 Начали работу ...\n");
						SetUserErrorMemD (UsrAbortMem, NULL);
						SetUserCheckMemD (Check, NULL);
				}

				~clsMemoryChecker ()
				{
					word			*	Null = NULL;
					void		 ** Ptr61 = (void **) MK_FP (0, 0x61 * 4);

					ClrFlagMemD (FDM_CheckVA);
					*Null = Int0;								*Ptr61 = Old61;

					::PutMsg ("\n══\x10 ОКОНЧИЛИ работу");

					#ifdef		__TIMED
						Time.Stop ();
						::PutMsg (" %f сек.", Time.GetTime ());
					#endif

					SetFlagMemD (FDM_CheckVA);
					SetFlagMemD (FDM_Detailed);
					DumpListAlloc__ ("\n\r───────────────  КОНЕЦ  ───────────────"
														"\n\rСпpавка по использованию памяти на выходе",
														DMPM_MODNAME, Out, NULL);
					getch ();
				}
		};

		static	clsMemoryChecker			MemoryChecker;

	#endif		//	__DEBUG
#else				//	__MAIN
	#error  Повтоpное включение Main.hpp
#endif			//	__MAIN
