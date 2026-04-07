//		B_Sensor.cpp		(c) T & R (WA) ş „®­¥æª, 19970

#include		"B_Sensor.hpp"
#include		"B_Sensor.inl"

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

clsBackSensor::
~clsBackSensor ()
{
}

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ³ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
clsEvent	*	clsBackSensor::
hSystem (clsInteract *This, clsEvent *Event)
{
	return Event;
}

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

#ifdef		__DEBUG
	char const *	clsBackSensor::
	NameOf () const
	{
		return ClassN;
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  pure virtual function  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
	#pragma		warn		-rvl

	//	FatalError ("%s%s %s", ClassN, NameOf (), PureV);

	#pragma		warn		+rvl
#endif		__DEBUG
