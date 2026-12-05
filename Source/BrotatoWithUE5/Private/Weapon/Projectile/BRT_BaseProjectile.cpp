// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Projectile/BRT_BaseProjectile.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "PaperSpriteComponent.h"
#include "Character/BRT_EnemyCharacter.h"


// Sets default values
ABRT_BaseProjectile::ABRT_BaseProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// 子弹出生点通常和发射者胶囊重叠，默认的 SpawnCollisionHandling 会把子弹挪位或直接生成失败
	SpawnCollisionHandlingMethod = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// ---- 碰撞体：作为根组件，供 ProjectileMovementComponent 扫掠移动 ----
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->InitSphereRadius(8.f);                            // 半径按实际像素尺寸在蓝图子类里调
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly); // 只做查询/扫掠，不参与刚体模拟
	CollisionComponent->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap);    
	CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);           
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap); // 玩家 Hurtbox、掉落物等区域：不挡子弹
	CollisionComponent->SetGenerateOverlapEvents(true);
	CollisionComponent->SetCanEverAffectNavigation(false); // 子弹不该影响导航网格

	// ---- 贴图：只做表现，挂在碰撞体下 ----
	SpriteComponent = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("SpriteComponent"));
	SpriteComponent->SetupAttachment(CollisionComponent);
	// 纸片精灵默认竖立在 3D 空间里，绕 Y 轴（Pitch）转 90 度让它躺平，正对俯视角相机
	SpriteComponent->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
	// 精灵自身不参与碰撞：命中判定统一交给 CollisionComponent，避免重复触发 OnComponentBeginOverlap
	SpriteComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	

	// InitialSpeed > 0 时，Velocity 只当作"方向"用，速度大小由 InitialSpeed 决定。
	// 配合 bInitialVelocityInLocalSpace（默认 true）：Velocity 会被 Actor 的旋转转成世界方向，
	// 所以 SpawnActor 时传什么 Rotation，子弹就朝哪飞，不用再手动算方向。
	ProjectileMovementComponent->Velocity = FVector::ForwardVector;
	ProjectileMovementComponent->InitialSpeed = 1500.f;
	ProjectileMovementComponent->MaxSpeed = 1500.f; // 限制上限，避免被外力加速后超速穿模

	// 2D 平面游戏：不吃重力、不弹跳（命中即交给 OnProjectileStop / 碰撞逻辑处理）
	ProjectileMovementComponent->ProjectileGravityScale = 0.f;
	ProjectileMovementComponent->bShouldBounce = false;

	// 让 Actor 的 Yaw 跟随飞行方向（bRotationRemainsVertical 保证只转 Yaw，
	// 纸片精灵不会歪掉，俯视角 2D 下正好表现为"枪口/弹头朝向飞行方向"）
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->bRotationRemainsVertical = true;

	// 锁定在 XY 平面（约束法线 = Z 轴），任何来源的 Z 向速度都会被裁掉，子弹不会飞出画面所在的平面
	ProjectileMovementComponent->SetPlaneConstraintEnabled(true);
	ProjectileMovementComponent->SetPlaneConstraintNormal(FVector(0.f, 0.f, 1.f));
}

// Called when the game starts or when spawned
void ABRT_BaseProjectile::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(CollisionComponent))
	{
		return;
	}

	// 绑定放在 BeginPlay：构造函数里绑的是 CDO 自身的委托，实例化后的绑定关系容易丢
	CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &ABRT_BaseProjectile::OnProjectileBeginOverlap);

	// 忽略发射者：子弹的出生点和发射者的胶囊必然是重叠的。
	// 注意 IgnoreActorWhenMoving 只影响扫掠，不会屏蔽 Overlap 事件，
	// 所以发射者自身的重叠由 HandleProjectileHit 里的 Owner 判断兜底挡掉。
	if (AActor* OwnerActor = GetOwner())
	{
		CollisionComponent->IgnoreActorWhenMoving(OwnerActor, true);
	}
}

void ABRT_BaseProjectile::OnProjectileBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsValid(OtherActor))
	{
		return;
	}
	if (!OtherActor->IsA<ABRT_EnemyCharacter>())
	{
		return;
	}
	
	
	// 调试输出：打印本次 Overlap 命中的对象
	if (OtherActor != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Projectile] %s 命中的 Actor: %s (类: %s), 组件: %s, 是否发射者: %s, bFromSweep: %s"),
			*GetName(),
			*OtherActor->GetName(),
			*OtherActor->GetClass()->GetName(),
			OtherComponent ? *OtherComponent->GetName() : TEXT("None"),
			OtherActor == GetOwner() ? TEXT("是") : TEXT("否"),
			bFromSweep ? TEXT("true") : TEXT("false"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[Projectile] %s 命中了空 Actor"), *GetName());
	}

	// Overlap 回调里的 SweepResult 只有"本帧扫掠过程中撞上来的重叠"才有效（子弹正好飞进目标）。
	// 传送、初始化、目标自己贴上来时它是空的，这里用子弹位置 + 飞行反方向兜一个结果出来，
	// 保证重写 HandleProjectileHit 时拿到的 HitLocation / HitNormal 始终可用。
	FHitResult Hit = SweepResult;
	if (!bFromSweep || Hit.GetComponent() == nullptr)
	{
		const FVector Direction = GetVelocity().GetSafeNormal();
		Hit = FHitResult(OtherActor, OtherComponent, GetActorLocation(), Direction.IsNearlyZero() ? FVector::UpVector : -Direction);
		Hit.bBlockingHit = false;
	}

	HandleProjectileHit(OtherActor, OtherComponent, Hit);
}

void ABRT_BaseProjectile::HandleProjectileHit(AActor* OtherActor, UPrimitiveComponent* OtherComponent, const FHitResult& Hit)
{
	// 兜底：IgnoreActorWhenMoving 之外的情况（例如被传送、重力重叠）也可能命中发射者
	if (OtherActor == GetOwner())
	{
		return;
	}

	// TODO: 伤害结算 / 命中特效在这里做（建议在蓝图子类或派生 C++ 类里重写）

	if (IsValid(ProjectileMovementComponent))
	{
		ProjectileMovementComponent->StopSimulating(Hit);
	}

	Destroy();
}

// Called every frame
void ABRT_BaseProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

