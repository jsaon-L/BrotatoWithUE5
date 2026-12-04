// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BRT_BaseCharacter.h"

#include "PaperSpriteComponent.h"
#include "Animation/BRT_PaperDollAnimComponent.h"
#include "BrotatoCore/Type/BRT_Types.h"
#include "BrotatoGAS/BRT_AbilitySystemComponent.h"
#include "BrotatoGAS/AttributeSet/BRT_AttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
ABRT_BaseCharacter::ABRT_BaseCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->GravityScale = 0.f;
	MoveComp->DefaultLandMovementMode = MOVE_Flying; // PhysWalking 的落地/穿插判定全部跳过
	
	MoveComp->MaxFlySpeed = 600.f;                  // 最高速度（Flying 模式用这个）
	MoveComp->MaxAcceleration = 100000.f;           // 起步瞬间到最高速
	MoveComp->BrakingDecelerationFlying = 100000.f; // 松手瞬间停住（默认 0 会滑行）

	// ---- 角色之间不互相阻挡/挤开 ----
	// Character 默认胶囊用 "Pawn" 预设，对 Pawn 通道是 Block，
	// 而角色移动（AddMovementInput -> CMC 扫掠）会被其它角色的胶囊挡住，表现为互相推挤。
	// Brotato 里所有单位都在同一平面自由穿插，所以把胶囊对 Pawn 的响应改成 Overlap：
	// 穿透不阻挡，但仍保留重叠事件（受击盒/拾取范围等靠 Overlap 探测的判定不受影响）。
	// 注意：若蓝图里把胶囊的 Collision Preset 又改回 Pawn，蓝图默认值会覆盖这里的设置。
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	

	AbilitySystemComponent = CreateDefaultSubobject<UBRT_AbilitySystemComponent>("AbilitySystemComponent");
	//单击游戏不同步
	AbilitySystemComponent->SetIsReplicated(false);
	//来自Gemini
	//对于 拥有该角色的客户端 (Owner)：采用 Full 模式，同步所有 GE 详情（以便 UI 显示 Buff 图标、剩余时间等）。
	//对于 其他观察者 (Simulated Proxies)：采用 Minimal 模式，只同步 Tags 和 Attributes。
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UBRT_AttributeSet>("AttributeSet");
	
	PaperDollAnim = CreateDefaultSubobject<UBRT_PaperDollAnimComponent>(TEXT("PaperDollAnim"));

	//用来显示的组件的根
	SpriteRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SpriteRoot"));
	SpriteRoot->SetupAttachment(GetCapsuleComponent());
	
	// 纸娃娃层级：身体精灵（Root）→ 腿部关节（LegL/LegR）→ 腿部精灵。
	// 位置按 Godot player.tscn 换算：Godot(x,y) -> UE(x,0,-y)，PPU=1（与腿部精灵 PixelsPerUnrealUnit 一致）。
	PaperDollBody = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("PaperDollBody"));
	PaperDollBody->SetupAttachment(SpriteRoot);
	PaperDollBody->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	PaperDollBody->SetTranslucentSortPriority(1); // 身体渲染在腿之前（Godot show_behind_parent）

}

void ABRT_BaseCharacter::HandleDeath()
{
	bAlive = false;
}

void ABRT_BaseCharacter::HandleRespawn()
{
	bAlive = true;
}



// Called when the game starts or when spawned
void ABRT_BaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	//直接初始化
	if (!IsValid(AbilitySystemComponent))return;

	//初始化ASC
	AbilitySystemComponent->InitAbilityActorInfo(this,this);
	BindHealthChangedDelegate();
}


UAbilitySystemComponent* ABRT_BaseCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* ABRT_BaseCharacter::GetAttributeSet() const
{
	return  AttributeSet;
}

void ABRT_BaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	//反转朝向移动的方向
	const double velocityY = GetVelocity().Y;
	// if (bAlive && velocityY != 0)
	{
		if (velocityY > 0)
		{
			SpriteRoot->SetRelativeScale3D(FVector::One());
		}
		else if (velocityY < 0)
		{
			SpriteRoot->SetRelativeScale3D(FVector(-1,1,1));
		}
	}

}


EBRT_FacingDirection ABRT_BaseCharacter::GetFacingDirection() const
{
	const bool bFacingLeft = SpriteRoot && SpriteRoot->GetRelativeScale3D().X < 0.0;
	return bFacingLeft ? EBRT_FacingDirection::Left : EBRT_FacingDirection::Right;
}

void ABRT_BaseCharacter::BindHealthChangedDelegate()
{
	//监听属性变化
	UBRT_AttributeSet* BRT_Attributes = Cast<UBRT_AttributeSet>(GetAttributeSet());
	if (!IsValid(BRT_Attributes)) return;
	
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(BRT_Attributes->GetHealthAttribute())
	.AddUObject(this,&ThisClass::OnHealthChanged);
}

float ABRT_BaseCharacter::GetCharacterSpeed() const
{
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
 	return MoveComp->MaxFlySpeed;
}

void ABRT_BaseCharacter::SetCharacterSpeed(float speed) const
{
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->MaxFlySpeed = speed;
}

void ABRT_BaseCharacter::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue <= 0)
	{
		HandleDeath();
	}
}
