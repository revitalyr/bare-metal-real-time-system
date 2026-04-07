//		FIN_AUTO.hpp		(c) T & R (WA) þ ฎญฅๆช, 19970

#ifndef		__FIN_AUTO
	#define		__FIN_AUTO

	#ifndef		__DEFS
		#include		"DEFS.hpp"
	#endif		//__DEFS

	#ifndef		__V_AREA
		#include		"V_AREA.hpp"
	#endif		//__V_AREA

	#define		FINAL_STATE		clsFinitAuto::tState (ERR_IND)

	DEFCLASS	clsFinitAuto
	{
		//อออออออออออออออออออออออออ  ’จฏ๋    อออออออออออออออออออออออออออ
		public:
			typedef		uint			tState;
			enum			eNoteMode
			{
				PRE_ACTION, POST_ACTION
			};
			typedef		Boolean		(fAction) (tState OldState, tState NextState,
																		 uint Cmd, void *Tie);
			typedef		Boolean		(fDemon) (eNoteMode Mode, tState OldState,
																		tState *NextState, uint Cmd, void *Tie);

			struct		sJump
			{
				fAction			*	Act;
				tState				NextState;
				void				* Tie;
			};

		protected:
			struct		sNode
			{
				fAction			*	Act;
				void				* ActTie;
				tState				NextState;

											sNode ();
											sNode (sJump const &Jump);
				DCL_NAME_OF;
			};

			struct		sRowToAction
								:	public	clsVectPA <sNode>
			{
											sRowToAction ();
											~sRowToAction ();
				DCL_NAME_OF;
			};
			struct		sStateToRow
								:	public	clsVectPA <sRowToAction>
			{
											sStateToRow ();
											~sStateToRow ();
				DCL_NAME_OF;
			};

	//อออออออออออออออออออออออออ   ญญ๋ฅ  อออออออออออออออออออออออออออ
		private:
			sStateToRow			JumpTbl;
			fDemon				*	PreAct;
			void					* PreTie;
			fDemon				*	PostAct;
			void					* PostTie;
			tState					State;
		protected:
		//อออออออออออออออออออออออออ  ฅโฎค๋  อออออออออออออออออออออออออออ
		private:
		protected:
		public:
											clsFinitAuto	(uint QntState, uint QntCmd,
																		 sJump const *Jumps,
																		 tState FirstState = 0);
											clsFinitAuto	(clsFinitAuto const &ToCpy);
											~clsFinitAuto	();

			clsFinitAuto	&	operator =		(clsFinitAuto const &ToCpy);
			tState					GetState			()															const;
			void						SetDemon			(eNoteMode Style, fDemon *Demon,
																		 void *Tie);
			tState					Jump					(uint Cmd);
			DCL_NAME_OF;									//	ฌ๏ ชซ แแ 
	};

	#ifndef		__DEBUG
		#include		"FIN_AUTO.inl"
	#endif

#endif		//__FIN_AUTO