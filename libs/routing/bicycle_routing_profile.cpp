#include "routing/bicycle_routing_profile.hpp"

#include "platform/settings.hpp"

#include "base/assert.hpp"
#include "base/string_utils.hpp"

#include <sstream>

namespace routing
{
namespace
{
std::string_view constexpr kBicycleRoutingProfileSettingsKey = "bicycle_routing_profile";
}  // namespace

// BicycleRoutingProfile ----------------------------------------------------------------------------

BicycleRoutingProfile::BicycleRoutingProfile()
  : m_surfacePreference(kDefaultSurfacePreference)
  , m_climbDifficulty(kDefaultClimbDifficulty)
  , m_profileType(BicycleProfileType::Custom)
{}

void BicycleRoutingProfile::SetSurfacePreference(float value)
{
  m_surfacePreference = std::max(kMinValue, std::min(kMaxValue, value));
  m_profileType = BicycleProfileType::Custom;
}

void BicycleRoutingProfile::SetClimbDifficulty(float value)
{
  m_climbDifficulty = std::max(kMinValue, std::min(kMaxValue, value));
  m_profileType = BicycleProfileType::Custom;
}

void BicycleRoutingProfile::SetProfileType(BicycleProfileType type)
{
  if (type != BicycleProfileType::Custom)
  {
    *this = GetPreset(type);
    m_profileType = type;
  }
}

// static
BicycleRoutingProfile BicycleRoutingProfile::GetPreset(BicycleProfileType type)
{
  BicycleRoutingProfile profile;
  profile.m_profileType = type;

  switch (type)
  {
  case BicycleProfileType::RoadBike:
    profile.m_surfacePreference = 0.1f;
    profile.m_climbDifficulty = 0.9f;
    break;
  case BicycleProfileType::MountainBike:
    profile.m_surfacePreference = 0.9f;
    profile.m_climbDifficulty = 0.9f;
    break;
  case BicycleProfileType::Casual:
    profile.m_surfacePreference = 0.2f;
    profile.m_climbDifficulty = 0.3f;
    break;
  case BicycleProfileType::Custom:
    CHECK(false, ("GetPreset should not be called with Custom type"));
    break;
  case BicycleProfileType::Count:
    CHECK(false, ("Invalid bicycle profile type"));
    break;
  }
  return profile;
}

// static
BicycleRoutingProfile BicycleRoutingProfile::LoadFromSettings()
{
  std::string data;
  if (!settings::Get(kBicycleRoutingProfileSettingsKey, data))
    return BicycleRoutingProfile();

  std::istringstream ss(data);
  std::string token;

  BicycleRoutingProfile profile;

  if (std::getline(ss, token, ','))
  {
    if (!strings::to_float(token, profile.m_surfacePreference))
      profile.m_surfacePreference = kDefaultSurfacePreference;
  }

  if (std::getline(ss, token, ','))
  {
    if (!strings::to_float(token, profile.m_climbDifficulty))
      profile.m_climbDifficulty = kDefaultClimbDifficulty;
  }

  if (std::getline(ss, token, ','))
  {
    int type = 0;
    if (strings::to_int(token, type))
      profile.m_profileType = static_cast<BicycleProfileType>(type);
  }

  profile.m_surfacePreference = std::max(kMinValue, std::min(kMaxValue, profile.m_surfacePreference));
  profile.m_climbDifficulty = std::max(kMinValue, std::min(kMaxValue, profile.m_climbDifficulty));

  return profile;
}

// static
void BicycleRoutingProfile::SaveToSettings(BicycleRoutingProfile const & profile)
{
  std::ostringstream ss;
  ss << profile.m_surfacePreference << ","
     << profile.m_climbDifficulty << ","
     << static_cast<int>(profile.m_profileType);
  settings::Set(kBicycleRoutingProfileSettingsKey, ss.str());
}

std::string BicycleRoutingProfile::DebugPrint() const
{
  std::ostringstream ss;
  ss << "BicycleRoutingProfile { surface=" << m_surfacePreference
     << " climb=" << m_climbDifficulty
     << " type=" << ::routing::DebugPrint(m_profileType) << " }";
  return ss.str();
}

std::string DebugPrint(BicycleProfileType type)
{
  switch (type)
  {
  case BicycleProfileType::RoadBike: return "RoadBike";
  case BicycleProfileType::MountainBike: return "MountainBike";
  case BicycleProfileType::Casual: return "Casual";
  case BicycleProfileType::Custom: return "Custom";
  case BicycleProfileType::Count: return "Count";
  }
  UNREACHABLE();
}

}  // namespace routing
