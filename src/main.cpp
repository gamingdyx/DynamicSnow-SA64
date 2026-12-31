#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include <aml-psdk/game_sa/base/Timer.h>

#include <cstdint>
#include <random>
#include <algorithm>

MYMODCFG(net.dynamicsnow.sa64, Dynamic Snow SA64, 0.1, OpenAI)

namespace
{
    // Prototype scheduler only. This does NOT render snow particles yet.
    enum class SnowState : uint8_t { Clear, Snowing };

    constexpr uint32_t kEvaluationIntervalMs = 8u * 60u * 1000u;
    constexpr uint32_t kSnowMinDurationMs    = 90u * 1000u;
    constexpr uint32_t kSnowMaxDurationMs    = 180u * 1000u;
    constexpr int      kSnowChancePercent    = 18;

    SnowState g_state = SnowState::Clear;
    uint32_t g_nextEvaluation = 0;
    uint32_t g_snowEndsAt = 0;
    bool g_initialized = false;

    std::mt19937& Rng()
    {
        static std::mt19937 rng{std::random_device{}()};
        return rng;
    }

    uint32_t RandomDuration()
    {
        std::uniform_int_distribution<uint32_t> dist(
            kSnowMinDurationMs, kSnowMaxDurationMs);
        return dist(Rng());
    }

    bool Chance(int percent)
    {
        std::uniform_int_distribution<int> dist(1, 100);
        return dist(Rng()) <= std::clamp(percent, 0, 100);
    }

    // Unsigned subtraction keeps timer comparisons safe across wraparound.
    bool TimeReached(uint32_t now, uint32_t target)
    {
        return static_cast<int32_t>(now - target) >= 0;
    }

    void UpdateSnowSchedule()
    {
        const uint32_t now = static_cast<uint32_t>(
            CTimer::m_snTimeInMilliseconds);

        if (!g_initialized)
        {
            g_initialized = true;
            g_nextEvaluation = now + kEvaluationIntervalMs;
            return;
        }

        if (g_state == SnowState::Snowing)
        {
            if (TimeReached(now, g_snowEndsAt))
            {
                g_state = SnowState::Clear;
                g_nextEvaluation = now + kEvaluationIntervalMs;
                logger->Info("DynamicSnow: event ended; clear weather.");
            }
            return;
        }

        if (TimeReached(now, g_nextEvaluation))
        {
            g_nextEvaluation = now + kEvaluationIntervalMs;

            if (Chance(kSnowChancePercent))
            {
                g_state = SnowState::Snowing;
                g_snowEndsAt = now + RandomDuration();
                logger->Info("DynamicSnow: snow event scheduled.");
            }
        }
    }
}

DECL_HOOKv(CTimer__Update)
{
    CTimer__Update();
    UpdateSnowSchedule();
}

ON_MOD_LOAD()
{
    logger->SetTag("DynamicSnowSA64");
    HOOK(CTimer__Update, CTimer::Update);
    logger->Info("Loaded scheduler prototype for GTA SA 2.10 ARM64.");
}
