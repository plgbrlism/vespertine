#pragma once

#include "render/animation/motion_scheme.h"
#include "ui/signal.h"

#include <cstdint>
#include <unordered_set>

class AnimationManager;

class MotionService {
public:
  static MotionService& instance();

  MotionService(const MotionService&) = delete;
  MotionService& operator=(const MotionService&) = delete;

  void registerManager(AnimationManager* manager);
  void unregisterManager(AnimationManager* manager);

  void setEnabled(bool enabled);
  void setSpeed(float speed);
  void setPressMorphSpeed(float speed);

  void setMotionConfig(const MotionConfig& config);
  const MotionConfig& motionConfig() const;
  SpringSpec resolve(SpringToken token) const;
  SpringSpec resolvePressMorph() const;

  bool enabled() const noexcept { return m_enabled; }
  Signal<>& resumed() noexcept { return m_resumed; }
  float speed() const noexcept { return m_speed; }
  float pressMorphSpeed() const noexcept { return m_pressMorphSpeed; }

private:
  MotionService() = default;

  Signal<> m_resumed;
  bool m_enabled = true;
  float m_speed = 1.0F;
  float m_pressMorphSpeed = 1.0F;
  MotionConfig m_motionConfig;
  std::unordered_set<AnimationManager*> m_managers;
};
