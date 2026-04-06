#pragma once

#include <cstdint>
#include <string>

namespace routing
{
enum class BicycleProfileType : uint8_t
{
  RoadBike = 0,
  MountainBike = 1,
  Casual = 2,
  Custom = 3,
  Count = 4
};

class BicycleRoutingProfile
{
public:
  static constexpr float kMinValue = 0.0f;
  static constexpr float kMaxValue = 1.0f;
  static constexpr float kDefaultSurfacePreference = 0.3f;
  static constexpr float kDefaultClimbDifficulty = 0.5f;

  BicycleRoutingProfile();

  static BicycleRoutingProfile GetPreset(BicycleProfileType type);
  static BicycleRoutingProfile LoadFromSettings();
  static void SaveToSettings(BicycleRoutingProfile const & profile);

  float GetSurfacePreference() const { return m_surfacePreference; }
  void SetSurfacePreference(float value);

  float GetClimbDifficulty() const { return m_climbDifficulty; }
  void SetClimbDifficulty(float value);

  BicycleProfileType GetCurrentProfileType() const { return m_profileType; }
  void SetProfileType(BicycleProfileType type);

  std::string DebugPrint() const;

private:
  float m_surfacePreference;
  float m_climbDifficulty;
  BicycleProfileType m_profileType;
};

std::string DebugPrint(BicycleProfileType type);

}  // namespace routing
