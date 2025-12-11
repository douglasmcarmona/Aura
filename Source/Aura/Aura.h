// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * Highlights actors in red
 */
#define CUSTOM_DEPTH_RED 250
/**
 * Highlights actors in blue
 */
#define CUSTOM_DEPTH_BLUE 251
/**
 * Highlights actors in tan
 */
#define CUSTOM_DEPTH_TAN 252

#define ECC_Projectile ECollisionChannel::ECC_GameTraceChannel1
#define ECC_Target ECollisionChannel::ECC_GameTraceChannel2
#define ECC_VisibilityWithExceptions ECollisionChannel::ECC_GameTraceChannel3