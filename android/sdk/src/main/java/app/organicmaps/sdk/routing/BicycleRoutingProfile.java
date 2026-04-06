package app.organicmaps.sdk.routing;

import android.content.Context;
import android.content.SharedPreferences;
import app.organicmaps.sdk.settings.BicycleProfileType;

public final class BicycleRoutingProfile
{
  private static final String PREFS_NAME = "bicycle_routing_profile";
  private static final String KEY_SURFACE = "surface_preference";
  private static final String KEY_CLIMB = "climb_difficulty";
  private static final String KEY_TYPE = "profile_type";

  private static final float DEFAULT_SURFACE = 0.3f;
  private static final float DEFAULT_CLIMB = 0.5f;

  private float mSurfacePreference;
  private float mClimbDifficulty;
  private BicycleProfileType mProfileType;

  public BicycleRoutingProfile()
  {
    mSurfacePreference = DEFAULT_SURFACE;
    mClimbDifficulty = DEFAULT_CLIMB;
    mProfileType = BicycleProfileType.Custom;
  }

  private static SharedPreferences getPrefs(Context context)
  {
    return context.getApplicationContext().getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE);
  }

  public static BicycleRoutingProfile load(Context context)
  {
    BicycleRoutingProfile profile = new BicycleRoutingProfile();
    SharedPreferences prefs = getPrefs(context);
    
    profile.mSurfacePreference = prefs.getFloat(KEY_SURFACE, DEFAULT_SURFACE);
    profile.mClimbDifficulty = prefs.getFloat(KEY_CLIMB, DEFAULT_CLIMB);
    
    int typeOrdinal = prefs.getInt(KEY_TYPE, BicycleProfileType.Custom.ordinal());
    if (typeOrdinal >= 0 && typeOrdinal < BicycleProfileType.values().length)
      profile.mProfileType = BicycleProfileType.values()[typeOrdinal];
    else
      profile.mProfileType = BicycleProfileType.Custom;
    
    return profile;
  }

  public static void save(Context context, BicycleRoutingProfile profile)
  {
    SharedPreferences prefs = getPrefs(context);
    prefs.edit()
        .putFloat(KEY_SURFACE, profile.mSurfacePreference)
        .putFloat(KEY_CLIMB, profile.mClimbDifficulty)
        .putInt(KEY_TYPE, profile.mProfileType.ordinal())
        .apply();
  }

  public static BicycleRoutingProfile getPreset(BicycleProfileType preset)
  {
    BicycleRoutingProfile profile = new BicycleRoutingProfile();
    switch (preset)
    {
      case RoadBike:
        profile.mSurfacePreference = 0.1f;
        profile.mClimbDifficulty = 0.9f;
        profile.mProfileType = BicycleProfileType.RoadBike;
        break;
      case MountainBike:
        profile.mSurfacePreference = 0.9f;
        profile.mClimbDifficulty = 0.9f;
        profile.mProfileType = BicycleProfileType.MountainBike;
        break;
      case Casual:
        profile.mSurfacePreference = 0.2f;
        profile.mClimbDifficulty = 0.3f;
        profile.mProfileType = BicycleProfileType.Casual;
        break;
      case Custom:
        return new BicycleRoutingProfile();
    }
    return profile;
  }

  public float getSurfacePreference()
  {
    return mSurfacePreference;
  }

  public void setSurfacePreference(float value)
  {
    mSurfacePreference = Math.max(0.0f, Math.min(1.0f, value));
    mProfileType = BicycleProfileType.Custom;
  }

  public float getClimbDifficulty()
  {
    return mClimbDifficulty;
  }

  public void setClimbDifficulty(float value)
  {
    mClimbDifficulty = Math.max(0.0f, Math.min(1.0f, value));
    mProfileType = BicycleProfileType.Custom;
  }

  public BicycleProfileType getProfileType()
  {
    return mProfileType;
  }

  public void setProfileType(BicycleProfileType type)
  {
    if (type != BicycleProfileType.Custom)
    {
      BicycleRoutingProfile preset = getPreset(type);
      mSurfacePreference = preset.mSurfacePreference;
      mClimbDifficulty = preset.mClimbDifficulty;
    }
    mProfileType = type;
  }

  public boolean isModified(BicycleRoutingProfile original)
  {
    return mSurfacePreference != original.mSurfacePreference
        || mClimbDifficulty != original.mClimbDifficulty
        || mProfileType != original.mProfileType;
  }
}
