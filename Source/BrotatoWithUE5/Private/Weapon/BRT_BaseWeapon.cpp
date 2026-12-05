// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/BRT_BaseWeapon.h"

#include "EngineUtils.h"
#include "Components/SceneComponent.h"
#include "PaperSpriteComponent.h"
#include "BrotatoCore/Type/BRT_Types.h"
#include "BrotatoData/Weapon/BrotatoWeaponData.h"
#include "Character/BRT_EnemyCharacter.h"
#include "Character/BRT_PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"


ABRT_BaseWeapon::ABRT_BaseWeapon()
{
	PrimaryActorTick.bCanEverTick = true;

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SceneRoot->SetupAttachment(DefaultSceneRoot);
	
	SpriteAttach = CreateDefaultSubobject<USceneComponent>(TEXT("SpriteAttach"));
	SpriteAttach->SetupAttachment(SceneRoot);

	WeaponSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("WeaponSprite"));
	WeaponSprite->SetupAttachment(SpriteAttach);
	WeaponSprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponSprite->SetGenerateOverlapEvents(false);
	WeaponSprite->SetCastShadow(false);
}

void ABRT_BaseWeapon::BeginPlay()
{
	Super::BeginPlay();
	InitialSceneRootRotation = SceneRoot->GetRelativeRotation();

}

void ABRT_BaseWeapon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	TargetEnemy = GetEnemyTmp();

	//TODO:使用距离判断是只瞄准还是需要攻击
	if (TargetEnemy)
	{
		FVector Direction = TargetEnemy->GetActorLocation() - SceneRoot->GetComponentLocation();
		Direction.Z = 0.0;
	
		// 如果武器挂点跟d着角色翻转,就用这个试试
		// WeaponSprite->GetComponentTransform().TransformVector(FVector::ForwardVector)
		FVector Forward = SceneRoot->GetForwardVector();
		Forward.Z = 0.0;
		if (!Direction.IsNearlyZero() && !Forward.IsNearlyZero())
		{
			const double DeltaYaw = FMath::FindDeltaAngleDegrees(Forward.Rotation().Yaw, Direction.Rotation().Yaw);
			FQuat YawRotation = FRotator( 0.0,  DeltaYaw,0.0).Quaternion();
	
			SceneRoot->SetWorldRotation(YawRotation * SceneRoot->GetComponentQuat());

			double ScaleY = TargetEnemy->GetActorLocation().Y < SceneRoot->GetComponentLocation().Y?-1:1;
			SpriteAttach->SetRelativeScale3D(FVector(1,ScaleY,1));
		}
		else
		{
			ResetWeaponRotation();
		}
	}
	else
	{
		ResetWeaponRotation();
	}

	if (GetWorld()->GetTimeSeconds() > LastAttackTime + AttackCooldown)
	{
		LastAttackTime = GetWorld()->GetTimeSeconds();
		Attack();
	}
	
	
}



void ABRT_BaseWeapon::InitWeaponData(UObject* InWeaponOwner, UBrotatoWeaponData* InWeaponData)
{
	if (!InWeaponOwner)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: InitializeWeapon InWeaponOwner收到空数据!!!"), *GetName());
	}
	if (!InWeaponData)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: InitializeWeapon InWeaponData收到空数据!!!"), *GetName());
	}
	
	WeaponOwner = InWeaponOwner;
	WeaponData = InWeaponData;
	if (InWeaponData)
	{
		WeaponStats = InWeaponData->Stats;
	}
}

//TODO:临时调试用来获取敌人,后续挪到EnemySubsystem中统一管理敌人
ABRT_EnemyCharacter* ABRT_BaseWeapon::GetEnemyTmp() const
{
	const UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}
	
	TActorIterator<ABRT_EnemyCharacter> It(World);

	if (!It)
	{
		return nullptr;
	}
	return *It;
}

void ABRT_BaseWeapon::ResetWeaponRotation()
{
	double ScaleX = 1;
	if (ABRT_PlayerCharacter* Player = Cast<ABRT_PlayerCharacter>(WeaponOwner))
	{
		// 使用 Player
		ScaleX = Player->GetFacingDirection() == EBRT_FacingDirection::Right ? 1: -1;
	}

	SpriteAttach->SetRelativeScale3D(FVector(ScaleX,1,1));
	SceneRoot->SetRelativeRotation(InitialSceneRootRotation);
}

void ABRT_BaseWeapon::Attack()
{
	
}
