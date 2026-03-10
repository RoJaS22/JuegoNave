// Copyright Epic Games, Inc. All Rights Reserved.

#include "JuegoNaveGameMode.h"
#include "JuegoNavePawn.h"

AJuegoNaveGameMode::AJuegoNaveGameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = AJuegoNavePawn::StaticClass();
}

