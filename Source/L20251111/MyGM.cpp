// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGM.h"
#include "MyPawn.h"
#include "MyPC.h"

AMyGM::AMyGM()
{
	DefaultPawnClass = AMyPawn::StaticClass();
	PlayerControllerClass = AMyPC::StaticClass();
}
