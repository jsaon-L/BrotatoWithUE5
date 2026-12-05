// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/BRT_RangedWeapon.h"

#include "Components/SceneComponent.h"
#include "BrotatoData/Weapon/BrotatoWeaponData.h"
#include "BrotatoData/Weapon/Ranged/BRT_Weapon_Stats_Ranged.h"
#include "Weapon/Projectile/BRT_BaseProjectile.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

ABRT_RangedWeapon::ABRT_RangedWeapon()
{
	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	MuzzlePoint->SetupAttachment(SpriteAttach);
	MuzzlePoint->SetRelativeLocation(FVector(50.0, 0.0, 0.0));
}

FTransform ABRT_RangedWeapon::GetMuzzleTransform() const
{
	if (!MuzzlePoint)
	{
		return GetActorTransform();
	}
	return MuzzlePoint->GetComponentTransform();
}

void ABRT_RangedWeapon::Attack()
{
	Super::Attack();
	
	UBRT_Weapon_Stats_Ranged* Weapon_Stats_Ranged = Cast<UBRT_Weapon_Stats_Ranged>(WeaponStats);
	if (Weapon_Stats_Ranged && Weapon_Stats_Ranged->ProjectileClass && GetWorld())
	{
		const FTransform MuzzleTransform = GetMuzzleTransform();

		FActorSpawnParameters SpawnParameters;
		SpawnParameters.Owner = this;
		SpawnParameters.Instigator = GetInstigator();
		SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		//TODO：把子弹射速等子弹参数写入子弹里
		GetWorld()->SpawnActor<ABRT_BaseProjectile>(Weapon_Stats_Ranged->ProjectileClass, MuzzleTransform, SpawnParameters);

		// 开枪音效：从音效池随机一条，在枪口位置播放
		if (Weapon_Stats_Ranged->ShootingSounds.Num() > 0)
		{
			const int32 SoundIndex = FMath::RandRange(0, Weapon_Stats_Ranged->ShootingSounds.Num() - 1);
			if (USoundBase* ShootingSound = Weapon_Stats_Ranged->ShootingSounds[SoundIndex])
			{
				// dB -> 线性增益（例如 -5 dB ≈ 0.562）
				const float VolumeMultiplier = FMath::Pow(10.0f, Weapon_Stats_Ranged->SoundDbMod / 20.0f);
				// pitch 随机 ±0.2
				const float PitchMultiplier = FMath::FRandRange(0.8f, 1.2f);

				UGameplayStatics::PlaySoundAtLocation(
					this,
					ShootingSound,
					MuzzleTransform.GetLocation(),
					FRotator::ZeroRotator,
					VolumeMultiplier,
					PitchMultiplier,
					0.0f,
					nullptr,
					nullptr,
					GetInstigator());
			}
		}
	}
	
}
