// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BRT_EnemyCharacter.h"

#include "Animation/BRT_PaperDollAnimComponent.h"
#include "Character/BRT_EnemyMovementBehaviorComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
ABRT_EnemyCharacter::ABRT_EnemyCharacter()
{

	// 移动策略 / 速度 / 击退 / 冲撞锁定都由这个组件驱动
	MovementBehavior = CreateDefaultSubobject<UBRT_EnemyMovementBehaviorComponent>(TEXT("MovementBehavior"));

	// ---- 2D 平面化：Brotato 是俯视 2D，敌人只在 XY 平面移动、不吃重力 ----
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->bRunPhysicsWithNoController = true;   // 关键：无 Controller 也走物理
	MoveComp->bOrientRotationToMovement = false;    // 朝向由纸娃娃镜像控制
	MoveComp->bUseControllerDesiredRotation = false;
	MoveComp->GravityScale = 0.f;                   // 2D 平面：不吃重力
	MoveComp->DefaultLandMovementMode = MOVE_Flying; // PhysWalking 的落地/穿插判定全部跳过
}

// Called when the game starts or when spawned
void ABRT_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (PaperDollAnim)
	{
		PaperDollAnim->PlayAnimByName(FName(TEXT("idle")));
		//参考来自Enemy.gd 给敌人动画随机变速
		PaperDollAnim->SetPlayRate(FMath::FRandRange(1.f, 3.f));
	}
	

	// 对应 enemy.gd：被击退时不能造成接触伤害
	if (IsValid(MovementBehavior))
	{
		MovementBehavior->OnKnockedBackChanged.AddUniqueDynamic(this, &ThisClass::HandleKnockedBackChanged);
	}
}

void ABRT_EnemyCharacter::HandleDeath()
{
	Super::HandleDeath();

	if (IsValid(MovementBehavior))
	{
		MovementBehavior->HandleOwnerDeath();
	}
}

void ABRT_EnemyCharacter::HandleKnockedBackChanged(bool bKnockedBack)
{
	OnContactDamageSuppressedChanged(bKnockedBack);
}
