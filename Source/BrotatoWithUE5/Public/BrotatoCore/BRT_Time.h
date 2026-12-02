#pragma once
#include "CoreMinimal.h"

namespace BrotatoTime
{
	/** 原作帧 → 秒（仅供导入器与文档对照使用，运行时不应再出现帧） */
	FORCEINLINE constexpr float FramesToSeconds(int32 Frames) { return Frames / 60.f; }
	

	/** ★ 帧率无关的指数衰减：原作"每帧 ×k" → Rate = -60·ln(k) */
	FORCEINLINE float DecayRateFromPerFrameFactor(float K) { return -60.f * FMath::Loge(K); }
	constexpr float KnockbackDecayRate = 6.3216f;      // k = 0.9 → 0.364 s 剩 10%（原作 0.37 s）

	FORCEINLINE float ApplyExpDecay(float Value, float Rate, float DeltaTime)
	{ return Value * FMath::Exp(-Rate * DeltaTime); }

	/** 按秒节流（替代"每 N 帧"计数） */
	struct FIntervalAccumulator
	{
		float Accum = 0.f, Interval = 1.f;
		int32 Advance(float DeltaTime)          // 返回本 Tick 应触发次数
		{
			Accum += DeltaTime;
			int32 N = 0;
			while (Accum >= Interval) { Accum -= Interval; ++N; }
			return N;
		}
	};
}