#pragma once

#include "CoreMinimal.h"
#include "Math/RandomStream.h"

/** ★ 随机流分区：离散事件流（Shop/Loot/Spawn）与帧率无关 → 严格可复现 */
UENUM()
enum class EBrotatoRngChannel : uint8
{
    Shop,        // 商店抽取、重掷、Tier 抽取
    Loot,        // 掉落、材料、宝箱
    Spawn,       // 波次刷怪、精英抽取、兽潮
    Combat,      // 暴击、闪避、燃烧点燃、吸血、冷却抖动
    Cosmetic,    // 纯表现：屏震、音高、粒子（不参与复现）
    Count
};

class FBRT_Random
{
public:
	void Seed(int32 InSeed) { Stream.Initialize(InSeed); CallCount = 0; }
	int32 GetInitialSeed() const { return Stream.GetInitialSeed(); }

	/** [0, 1)，对齐 Godot randf() */
	float Rand()                       { ++CallCount; return Stream.FRand(); }
	float RandRange(float A, float B)  { ++CallCount; return A + (B - A) * Stream.FRand(); }
	/** [A, B] 闭区间，对齐 Godot randi_range */
	int32 RandInt(int32 A, int32 B)    { ++CallCount; return Stream.RandRange(A, B); }

	template<typename T>
	const T& RandElement(const TArray<T>& Arr)
	{ checkf(Arr.Num() > 0, TEXT("RandElement on empty array")); return Arr[RandInt(0, Arr.Num()-1)]; }

	/** 洗牌（商店池、精英抽取），必须走本函数以保证确定性 */
	template<typename T> void Shuffle(TArray<T>& Arr)
	{ for (int32 i = Arr.Num()-1; i > 0; --i) { Arr.Swap(i, RandInt(0, i)); } }

	// ── ★ 严格对齐原作的两种判定：比较符不同，切勿统一 ──────────────
	/** Utils.get_chance_success：randf() <= chance，且 chance == 0 直接 false
	 *  用于：暴击、消耗品掉落、材料掉落、爆炸触发、燃烧触发、刷怪组 spawn_chance */
	bool ChanceSuccess(float Chance)
	{ return Chance != 0.f && Rand() <= Chance; }

	/** 闪避判定：randf() < chance（严格小于）
	 *  用于：dodge、吸血 roll、特效播放概率 randf() < effect_scale */
	bool StrictRoll(float Chance) { return Rand() < Chance; }

	/** 确定性追踪用（LogBrotatoDet） */
	int64 GetCallCount() const { return CallCount; }

private:
	FRandomStream Stream;
	int64 CallCount = 0;
	
};
