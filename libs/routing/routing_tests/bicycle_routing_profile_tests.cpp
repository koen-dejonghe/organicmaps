#include "testing/testing.hpp"

#include "routing/bicycle_routing_profile.hpp"
#include "routing/edge_estimator.hpp"

#include "geometry/point_with_altitude.hpp"

#include <cmath>

namespace
{
using namespace routing;

// Test that climb difficulty parameter affects the penalty
UNIT_TEST(BicycleClimbPenalty_ClimbDifficulty_AffectsPenalty)
{
  double const moderateSlope = 0.05;  // 5% grade
  geometry::Altitude const altitude = 100.0;

  // With default difficulty (0.5), penalty should be moderate
  double const defaultPenalty = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, moderateSlope, altitude, 0.5f);
  
  // With easy preference (0.0), penalty should be higher (steeper is worse)
  double const easyPenalty = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, moderateSlope, altitude, 0.0f);
  
  // With steep preference (1.0), penalty should be lower (steeper is acceptable)
  double const steepPenalty = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, moderateSlope, altitude, 1.0f);

  // Easy should have higher penalty than default
  TEST_GREATER(easyPenalty, defaultPenalty, ("Easy climb preference should result in higher penalty"));
  
  // Default should have higher penalty than steep preference
  TEST_GREATER(defaultPenalty, steepPenalty, ("Default climb preference should result in higher penalty than steep preference"));
}

// Test that the penalty adjustment is bounded
UNIT_TEST(BicycleClimbPenalty_ClimbDifficulty_Bounded)
{
  double const steepSlope = 0.15;  // 15% grade
  geometry::Altitude const altitude = 100.0;

  // Even with extreme preferences, penalty should stay within reasonable bounds
  double const easyPenalty = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, steepSlope, altitude, 0.0f);
  double const steepPenalty = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, steepSlope, altitude, 1.0f);

  // Penalty should always be at least 1.0 (flat) and at most 10.0 (max factor)
  TEST_ALMOST_EQUAL_ABS(easyPenalty, 10.0, 0.1, ("Easy preference should result in maximum penalty for steep slope"));
  TEST_LESS(steepPenalty, 10.0, ("Steep preference should not reach maximum penalty"));
}

// Test BicycleRoutingProfile defaults
UNIT_TEST(BicycleRoutingProfile_DefaultValues)
{
  BicycleRoutingProfile profile;
  
  TEST_ALMOST_EQUAL_ABS(profile.GetSurfacePreference(), BicycleRoutingProfile::kDefaultSurfacePreference, 0.001f, ());
  TEST_ALMOST_EQUAL_ABS(profile.GetClimbDifficulty(), BicycleRoutingProfile::kDefaultClimbDifficulty, 0.001f, ());
  TEST_EQUAL(profile.GetCurrentProfileType(), BicycleProfileType::Custom, ());
}

// Test BicycleRoutingProfile preset values
UNIT_TEST(BicycleRoutingProfile_Presets)
{
  // Road Bike: prefer paved, allow steep
  {
    auto const profile = BicycleRoutingProfile::GetPreset(BicycleProfileType::RoadBike);
    TEST_LESS(profile.GetSurfacePreference(), 0.2f, ("Road bike should prefer paved"));
    TEST_GREATER(profile.GetClimbDifficulty(), 0.8f, ("Road bike should allow steep climbs"));
  }
  
  // Mountain Bike: allow unpaved, allow steep
  {
    auto const profile = BicycleRoutingProfile::GetPreset(BicycleProfileType::MountainBike);
    TEST_GREATER(profile.GetSurfacePreference(), 0.8f, ("Mountain bike should allow unpaved"));
    TEST_GREATER(profile.GetClimbDifficulty(), 0.8f, ("Mountain bike should allow steep climbs"));
  }
  
  // Casual: prefer paved, avoid steep
  {
    auto const profile = BicycleRoutingProfile::GetPreset(BicycleProfileType::Casual);
    TEST_LESS(profile.GetSurfacePreference(), 0.3f, ("Casual should prefer paved"));
    TEST_LESS(profile.GetClimbDifficulty(), 0.4f, ("Casual should avoid steep climbs"));
  }
}

// Test BicycleRoutingProfile setters clamp values
UNIT_TEST(BicycleRoutingProfile_SettersClampValues)
{
  BicycleRoutingProfile profile;
  
  // Test surface preference clamping
  profile.SetSurfacePreference(-0.5f);
  TEST_ALMOST_EQUAL_ABS(profile.GetSurfacePreference(), 0.0f, 0.001f, ("Negative value should be clamped to 0"));
  
  profile.SetSurfacePreference(1.5f);
  TEST_ALMOST_EQUAL_ABS(profile.GetSurfacePreference(), 1.0f, 0.001f, ("Value > 1 should be clamped to 1"));
  
  // Test climb difficulty clamping
  profile.SetClimbDifficulty(-0.5f);
  TEST_ALMOST_EQUAL_ABS(profile.GetClimbDifficulty(), 0.0f, 0.001f, ("Negative value should be clamped to 0"));
  
  profile.SetClimbDifficulty(1.5f);
  TEST_ALMOST_EQUAL_ABS(profile.GetClimbDifficulty(), 1.0f, 0.001f, ("Value > 1 should be clamped to 1"));
}

// Test that setting a preset updates all values
UNIT_TEST(BicycleRoutingProfile_SetProfileType)
{
  BicycleRoutingProfile profile;
  
  profile.SetProfileType(BicycleProfileType::RoadBike);
  TEST_EQUAL(profile.GetCurrentProfileType(), BicycleProfileType::RoadBike, ());
  TEST_LESS(profile.GetSurfacePreference(), 0.2f, ("Road bike preset should set surface preference"));
  
  profile.SetProfileType(BicycleProfileType::MountainBike);
  TEST_EQUAL(profile.GetCurrentProfileType(), BicycleProfileType::MountainBike, ());
  TEST_GREATER(profile.GetSurfacePreference(), 0.8f, ("Mountain bike preset should set surface preference"));
}

// Test that manually changing values sets profile to Custom
UNIT_TEST(BicycleRoutingProfile_ManualChangeSetsCustom)
{
  BicycleRoutingProfile profile;
  
  profile.SetProfileType(BicycleProfileType::RoadBike);
  TEST_EQUAL(profile.GetCurrentProfileType(), BicycleProfileType::RoadBike, ());
  
  // Manually change surface preference
  profile.SetSurfacePreference(0.5f);
  TEST_EQUAL(profile.GetCurrentProfileType(), BicycleProfileType::Custom, ("Manual change should set type to Custom"));
}

// Test DebugPrint doesn't crash
UNIT_TEST(BicycleRoutingProfile_DebugPrint)
{
  BicycleRoutingProfile profile;
  std::string const debugStr = profile.DebugPrint();
  TEST(!debugStr.empty(), ("DebugPrint should return non-empty string"));
  
  // Test DebugPrint for each profile type
  for (int i = 0; i < static_cast<int>(BicycleProfileType::Count); ++i)
  {
    auto const type = static_cast<BicycleProfileType>(i);
    std::string const typeStr = DebugPrint(type);
    TEST(!typeStr.empty(), ("DebugPrint for type should return non-empty string"));
  }
}

// Test that flat terrain (slope = 0) is not affected by climb difficulty
UNIT_TEST(BicycleClimbPenalty_FlatTerrain_NotAffectedByDifficulty)
{
  double const flatTangent = 0.0;
  geometry::Altitude const altitude = 100.0;
  
  double const penaltyDefault = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, flatTangent, altitude, 0.5f);
  double const penaltyEasy = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, flatTangent, altitude, 0.0f);
  double const penaltySteep = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, flatTangent, altitude, 1.0f);
  
  TEST_ALMOST_EQUAL_ABS(penaltyDefault, 1.0, 0.001, ("Flat terrain should have penalty of 1.0"));
  TEST_ALMOST_EQUAL_ABS(penaltyEasy, 1.0, 0.001, ("Flat terrain should have penalty of 1.0 regardless of preference"));
  TEST_ALMOST_EQUAL_ABS(penaltySteep, 1.0, 0.001, ("Flat terrain should have penalty of 1.0 regardless of preference"));
}

// Test that downhill is not penalized as much
UNIT_TEST(BicycleClimbPenalty_Downhill_NotAffectedByDifficulty)
{
  double const downhillTangent = -0.05;  // 5% downhill
  geometry::Altitude const altitude = 100.0;
  
  double const penaltyDefault = GetBicycleClimbPenalty(EdgeEstimator::Purpose::Weight, downhillTangent, altitude, 0.5f);
  
  // Downhill should have penalty close to 1.0 (or slightly better for steep downhills)
  TEST_LESS_OR_EQUAL(penaltyDefault, 1.2, ("Downhill should not be significantly penalized"));
}

}  // namespace
