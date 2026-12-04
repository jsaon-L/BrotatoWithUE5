// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BRT_Types.generated.h"


/**
 * 物品类型枚举
 */
UENUM(BlueprintType)
enum class EBrotatoTier : uint8
{
	Common,
	Uncommon,
	Rare,
	Legendary
};

/**
 * 玩家朝向
 */
UENUM(BlueprintType)
enum class EBRT_FacingDirection : uint8
{
	Right,
	Left
};

namespace BrotatoConst
{
    // 时间（★ 全部为秒；括号内是原作帧值，仅供溯源）
    constexpr float LifestealCd          = 0.1f;    // 6 帧
    constexpr float HitFlash             = 0.1f;    // 6 帧
    constexpr float BurnTickBase         = 0.5f;    // 30 帧（可缩，下限 0.1 s）
    constexpr float BurnTickMin          = 0.1f;    // 6 帧
    constexpr float StackingPeriod       = 5.0f;    // 300 帧
    constexpr float HarvestDelay         = 0.667f;  // 40 帧
    constexpr float SpawnQueueInterval   = 0.05f;   // 3 帧 → 20 个/s
    constexpr float ProjectileLaunchDelay= 0.02f;   // 出膛停顿（原作 0.02 s）
    constexpr float ExplosionHitWindow   = 0.05f;   // 3 帧
    constexpr float ExplosionLifetime    = 3.0f;    // 180 帧
    constexpr float MaxSimDeltaTime      = 0.1f;    // ★ 单帧钳制上限
    constexpr float MinWeaponCooldown    = 1.f/30.f;// 2 帧
    constexpr float MinJitteredCooldown  = 1.f/60.f;// 1 帧

    // 距离 / 尺寸（px = uu）
    constexpr float PlayerBaseSpeed      = 450.f;
    constexpr float MinDistFromPlayer    = 300.f;
    constexpr float EdgeMapDist          = 64.f;
    constexpr float TileSize             = 64.f;
    constexpr float MinRange             = 25.f;
    constexpr float MinSweepDistance     = 250.f;
    constexpr float ExplosionBaseRadius  = 147.34f;
    constexpr float PickupBaseRadius     = 150.f;
    constexpr float PickupMinRadius      = 30.f;
    constexpr float CollisionCellSize    = 128.f;
    constexpr float MoveMargin           = 0.08f;

    // 数量上限
    constexpr int32 MaxGolds             = 50;
    constexpr int32 MaxStructures        = 100;
    constexpr int32 MaxGraphicalEffects  = 100;
    constexpr int32 MaxTexts             = 100;
    constexpr int32 MaxSoundsQueued      = 32;
    constexpr int32 MaxSoundPlayers      = 12;
    constexpr int32 DefaultMaxEnemies    = 100;

    // 规则默认值
    constexpr int32 NbOfWaves            = 20;
    constexpr int32 DefaultWeaponSlot    = 6;
    constexpr float DefaultDodgeCap      = 60.f;
    constexpr float DefaultHpCap         = 999999.f;
    constexpr float DefaultSpeedCap      = 999999.f;
    constexpr float DefaultGoldDrops     = 100.f;
    constexpr float DefaultHarvestGrowth = 5.f;
    constexpr float MinDeathKnockback    = 15.f;
    constexpr float KnockbackDecayRate   = 6.3216f; // = -60·ln(0.9)，原作 lerp(→0, 0.1)/帧
    constexpr int32 NbShopItems          = 4;
    constexpr float ChanceWeapon         = 0.35f;
    constexpr float ChanceSameWeapon     = 0.20f;
    constexpr float ChanceSameWeaponSet  = 0.35f;
    constexpr float ChanceWantedItemTag  = 0.05f;
    constexpr float RecyclingBaseRate    = 0.25f;
}