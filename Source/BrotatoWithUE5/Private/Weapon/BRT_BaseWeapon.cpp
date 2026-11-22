// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/BRT_BaseWeapon.h"

#include "Components/SceneComponent.h"
#include "PaperSpriteComponent.h"


ABRT_BaseWeapon::ABRT_BaseWeapon()
{
	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SceneRoot->SetupAttachment(DefaultSceneRoot);

	WeaponSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("WeaponSprite"));
	WeaponSprite->SetupAttachment(SceneRoot);
	WeaponSprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponSprite->SetGenerateOverlapEvents(false);
	WeaponSprite->SetCastShadow(false);
}
