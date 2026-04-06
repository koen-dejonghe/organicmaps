#include <jni.h>

#include "app/organicmaps/sdk/Framework.hpp"
#include "app/organicmaps/sdk/core/jni_helper.hpp"

#include "routing/bicycle_routing_profile.hpp"

extern "C"
{
JNIEXPORT jfloat JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeGetDefaultSurfacePreference(JNIEnv *, jclass)
{
  return routing::BicycleRoutingProfile::kDefaultSurfacePreference;
}

JNIEXPORT jfloat JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeGetDefaultClimbDifficulty(JNIEnv *, jclass)
{
  return routing::BicycleRoutingProfile::kDefaultClimbDifficulty;
}

JNIEXPORT jfloat JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeGetSurfacePreference(JNIEnv *, jclass)
{
  routing::BicycleRoutingProfile profile = routing::BicycleRoutingProfile::LoadFromSettings();
  return profile.GetSurfacePreference();
}

JNIEXPORT void JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeSetSurfacePreference(JNIEnv *, jclass, jfloat value)
{
  routing::BicycleRoutingProfile profile = routing::BicycleRoutingProfile::LoadFromSettings();
  profile.SetSurfacePreference(value);
  routing::BicycleRoutingProfile::SaveToSettings(profile);
}

JNIEXPORT jfloat JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeGetClimbDifficulty(JNIEnv *, jclass)
{
  routing::BicycleRoutingProfile profile = routing::BicycleRoutingProfile::LoadFromSettings();
  return profile.GetClimbDifficulty();
}

JNIEXPORT void JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeSetClimbDifficulty(JNIEnv *, jclass, jfloat value)
{
  routing::BicycleRoutingProfile profile = routing::BicycleRoutingProfile::LoadFromSettings();
  profile.SetClimbDifficulty(value);
  routing::BicycleRoutingProfile::SaveToSettings(profile);
}

JNIEXPORT jint JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeGetProfileType(JNIEnv *, jclass)
{
  routing::BicycleRoutingProfile profile = routing::BicycleRoutingProfile::LoadFromSettings();
  return static_cast<jint>(profile.GetCurrentProfileType());
}

JNIEXPORT void JNICALL Java_app_organicmaps_sdk_routing_BicycleRoutingProfile_nativeSetProfileType(JNIEnv *, jclass, jint type)
{
  routing::BicycleRoutingProfile profile = routing::BicycleRoutingProfile::LoadFromSettings();
  auto const profileType = static_cast<routing::BicycleProfileType>(type);
  profile.SetProfileType(profileType);
  routing::BicycleRoutingProfile::SaveToSettings(profile);
}
}
