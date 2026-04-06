package app.organicmaps.settings;

import android.app.Activity;
import android.os.Bundle;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.ArrayAdapter;
import android.widget.CompoundButton;
import android.widget.LinearLayout;
import android.widget.Spinner;
import androidx.annotation.NonNull;
import androidx.annotation.Nullable;
import androidx.appcompat.widget.SwitchCompat;
import app.organicmaps.R;
import app.organicmaps.base.BaseMwmToolbarFragment;
import app.organicmaps.sdk.Framework;
import app.organicmaps.sdk.Router;
import app.organicmaps.sdk.routing.BicycleRoutingProfile;
import app.organicmaps.sdk.routing.RoutingController;
import app.organicmaps.sdk.routing.RoutingOptions;
import app.organicmaps.sdk.settings.BicycleProfileType;
import app.organicmaps.sdk.settings.RoadType;
import com.google.android.material.slider.Slider;
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Objects;
import java.util.Set;

public class DrivingOptionsFragment extends BaseMwmToolbarFragment
{
  public static final String BUNDLE_ROAD_TYPES = "road_types";
  public static final String BUNDLE_BICYCLE_PROFILE = "bicycle_profile";

  @NonNull
  private Set<RoadType> mRoadTypes = Collections.emptySet();

  @Nullable
  private BicycleRoutingProfile mBicycleProfile;
  @Nullable
  private BicycleRoutingProfile mOriginalBicycleProfile;

  @Nullable
  private Slider mSurfaceSlider;
  @Nullable
  private Slider mClimbSlider;
  @Nullable
  private Spinner mProfileSpinner;
  @Nullable
  private LinearLayout mBicycleOptionsContainer;
  @Nullable
  private View mDirtyRoadsRow;

  @Nullable
  @Override
  public View onCreateView(@NonNull LayoutInflater inflater, @Nullable ViewGroup container,
                           @Nullable Bundle savedInstanceState)
  {
    View root = inflater.inflate(R.layout.fragment_driving_options, container, false);
    initViews(root);
    
    boolean isBicycle = RoutingController.get().getLastRouterType() == Router.Bicycle;
    
    mRoadTypes = savedInstanceState != null && savedInstanceState.containsKey(BUNDLE_ROAD_TYPES)
                   ? makeRouteTypes(savedInstanceState)
                   : RoutingOptions.getActiveRoadTypes();
    
    if (isBicycle)
    {
      mBicycleProfile = savedInstanceState != null && savedInstanceState.containsKey(BUNDLE_BICYCLE_PROFILE)
                        ? makeBicycleProfile(savedInstanceState)
                        : BicycleRoutingProfile.load(requireContext());
      mOriginalBicycleProfile = BicycleRoutingProfile.load(requireContext());
      showBicycleOptions(root);
    }
    
    return root;
  }

  private void showBicycleOptions(@NonNull View root)
  {
    // Hide the "Avoid unpaved roads" row since it's covered by surface slider
    if (mDirtyRoadsRow != null)
      mDirtyRoadsRow.setVisibility(View.GONE);

    View bicycleOptions = LayoutInflater.from(requireContext())
        .inflate(R.layout.layout_bicycle_options, null);
    
    if (bicycleOptions == null)
      return;
    
    mProfileSpinner = bicycleOptions.findViewById(R.id.bicycle_profile_spinner);
    mSurfaceSlider = bicycleOptions.findViewById(R.id.surface_slider);
    mClimbSlider = bicycleOptions.findViewById(R.id.climb_slider);
    
    initBicycleViews(bicycleOptions);
    
    LinearLayout mainLayout = root.findViewById(R.id.driving_options_content);
    mainLayout.addView(bicycleOptions);
  }

  private void initBicycleViews(@NonNull View root)
  {
    if (mProfileSpinner != null)
    {
      List<String> profileNames = new ArrayList<>();
      profileNames.add(getString(R.string.bicycle_profile_road));
      profileNames.add(getString(R.string.bicycle_profile_mountain));
      profileNames.add(getString(R.string.bicycle_profile_casual));
      profileNames.add(getString(R.string.bicycle_profile_custom));
      
      ArrayAdapter<String> adapter = new ArrayAdapter<>(requireContext(),
          android.R.layout.simple_spinner_item, profileNames);
      adapter.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
      mProfileSpinner.setAdapter(adapter);
      
      if (mBicycleProfile != null)
      {
        mProfileSpinner.setSelection(mBicycleProfile.getProfileType().ordinal());
      }
      
      mProfileSpinner.setOnItemSelectedListener(new android.widget.AdapterView.OnItemSelectedListener()
      {
        @Override
        public void onItemSelected(android.widget.AdapterView<?> parent, View view, int position, long id)
        {
          if (mBicycleProfile == null)
            return;
          
          BicycleProfileType selectedType = BicycleProfileType.values()[position];
          if (selectedType != BicycleProfileType.Custom)
          {
            BicycleRoutingProfile preset = BicycleRoutingProfile.getPreset(selectedType);
            mBicycleProfile.setSurfacePreference(preset.getSurfacePreference());
            mBicycleProfile.setClimbDifficulty(preset.getClimbDifficulty());
            mBicycleProfile.setProfileType(selectedType);
            updateSliders();
          }
          else
          {
            mBicycleProfile.setProfileType(selectedType);
          }
          saveBicycleProfile();
        }

        @Override
        public void onNothingSelected(android.widget.AdapterView<?> parent) {}
      });
    }
    
    if (mSurfaceSlider != null && mBicycleProfile != null)
    {
      mSurfaceSlider.setValue(mBicycleProfile.getSurfacePreference() * 100);
      mSurfaceSlider.addOnChangeListener((slider, value, fromUser) -> {
        if (fromUser && mBicycleProfile != null)
        {
          mBicycleProfile.setSurfacePreference(value / 100f);
          mBicycleProfile.setProfileType(BicycleProfileType.Custom);
          updateSpinnerSelection();
          saveBicycleProfile();
        }
      });
    }
    
    if (mClimbSlider != null && mBicycleProfile != null)
    {
      mClimbSlider.setValue(mBicycleProfile.getClimbDifficulty() * 100);
      mClimbSlider.addOnChangeListener((slider, value, fromUser) -> {
        if (fromUser && mBicycleProfile != null)
        {
          mBicycleProfile.setClimbDifficulty(value / 100f);
          mBicycleProfile.setProfileType(BicycleProfileType.Custom);
          updateSpinnerSelection();
          saveBicycleProfile();
        }
      });
    }
  }

  private void updateSliders()
  {
    if (mSurfaceSlider != null && mBicycleProfile != null)
      mSurfaceSlider.setValue(mBicycleProfile.getSurfacePreference() * 100);
    if (mClimbSlider != null && mBicycleProfile != null)
      mClimbSlider.setValue(mBicycleProfile.getClimbDifficulty() * 100);
  }

  private void updateSpinnerSelection()
  {
    if (mProfileSpinner != null && mBicycleProfile != null)
      mProfileSpinner.setSelection(mBicycleProfile.getProfileType().ordinal());
  }

  private void saveBicycleProfile()
  {
    if (mBicycleProfile != null)
    {
      BicycleRoutingProfile.save(requireContext(), mBicycleProfile);
      // Notify native code of the updated bicycle routing profile
      Framework.nativeSetBicycleRoutingProfile(
          mBicycleProfile.getSurfacePreference(),
          mBicycleProfile.getClimbDifficulty());
    }
  }

  @NonNull
  private Set<RoadType> makeRouteTypes(@NonNull Bundle bundle)
  {
    Set<RoadType> result = new HashSet<>();
    List<Integer> items = Objects.requireNonNull(bundle.getIntegerArrayList(BUNDLE_ROAD_TYPES));
    for (Integer each : items)
    {
      result.add(RoadType.values()[each]);
    }
    return result;
  }

  @Nullable
  private BicycleRoutingProfile makeBicycleProfile(@NonNull Bundle bundle)
  {
    int profileType = bundle.getInt(BUNDLE_BICYCLE_PROFILE, BicycleProfileType.Custom.ordinal());
    BicycleProfileType type = BicycleProfileType.values()[profileType];
    if (type == BicycleProfileType.Custom)
      return BicycleRoutingProfile.load(requireContext());
    return BicycleRoutingProfile.getPreset(type);
  }

  @Override
  public void onSaveInstanceState(@NonNull Bundle outState)
  {
    super.onSaveInstanceState(outState);
    
    ArrayList<Integer> savedRoadTypes = new ArrayList<>();
    for (RoadType each : mRoadTypes)
    {
      savedRoadTypes.add(each.ordinal());
    }
    outState.putIntegerArrayList(BUNDLE_ROAD_TYPES, savedRoadTypes);
    
    if (mBicycleProfile != null)
    {
      outState.putInt(BUNDLE_BICYCLE_PROFILE, mBicycleProfile.getProfileType().ordinal());
    }
  }

  private boolean areSettingsNotChanged()
  {
    Set<RoadType> lastActiveRoadTypes = RoutingOptions.getActiveRoadTypes();
    boolean roadTypesChanged = !mRoadTypes.equals(lastActiveRoadTypes);
    
    boolean bicycleProfileChanged = false;
    if (mBicycleProfile != null && mOriginalBicycleProfile != null)
    {
      bicycleProfileChanged = mBicycleProfile.isModified(mOriginalBicycleProfile);
    }
    
    return !roadTypesChanged && !bicycleProfileChanged;
  }

  @Override
  public boolean onBackPressed()
  {
    if (areSettingsNotChanged())
    {
      requireActivity().setResult(Activity.RESULT_CANCELED);
    }
    else
    {
      requireActivity().setResult(Activity.RESULT_OK);
      RoutingController.get().rebuildLastRoute();
    }

    return super.onBackPressed();
  }

  private void initViews(@NonNull View root)
  {
    SwitchCompat tollsBtn = root.findViewById(R.id.avoid_tolls_btn);
    tollsBtn.setChecked(RoutingOptions.hasOption(RoadType.Toll));
    CompoundButton.OnCheckedChangeListener tollBtnListener = new ToggleRoutingOptionListener(RoadType.Toll);
    tollsBtn.setOnCheckedChangeListener(tollBtnListener);

    SwitchCompat motorwaysBtn = root.findViewById(R.id.avoid_motorways_btn);
    motorwaysBtn.setChecked(RoutingOptions.hasOption(RoadType.Motorway));
    CompoundButton.OnCheckedChangeListener motorwayBtnListener = new ToggleRoutingOptionListener(RoadType.Motorway);
    motorwaysBtn.setOnCheckedChangeListener(motorwayBtnListener);

    SwitchCompat ferriesBtn = root.findViewById(R.id.avoid_ferries_btn);
    ferriesBtn.setChecked(RoutingOptions.hasOption(RoadType.Ferry));
    CompoundButton.OnCheckedChangeListener ferryBtnListener = new ToggleRoutingOptionListener(RoadType.Ferry);
    ferriesBtn.setOnCheckedChangeListener(ferryBtnListener);

    SwitchCompat dirtyRoadsBtn = root.findViewById(R.id.avoid_dirty_roads_btn);
    dirtyRoadsBtn.setChecked(RoutingOptions.hasOption(RoadType.Dirty));
    CompoundButton.OnCheckedChangeListener dirtyBtnListener = new ToggleRoutingOptionListener(RoadType.Dirty);
    dirtyRoadsBtn.setOnCheckedChangeListener(dirtyBtnListener);

    mDirtyRoadsRow = root.findViewById(R.id.avoid_dirty_roads_row);
  }

  private static class ToggleRoutingOptionListener implements CompoundButton.OnCheckedChangeListener
  {
    @NonNull
    private final RoadType mRoadType;

    private ToggleRoutingOptionListener(@NonNull RoadType roadType)
    {
      mRoadType = roadType;
    }

    @Override
    public void onCheckedChanged(CompoundButton buttonView, boolean isChecked)
    {
      if (isChecked)
        RoutingOptions.addOption(mRoadType);
      else
        RoutingOptions.removeOption(mRoadType);
    }
  }
}
