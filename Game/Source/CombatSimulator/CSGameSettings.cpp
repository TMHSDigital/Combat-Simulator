#include "CSGameSettings.h"

#include "CombatSimulator.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "Misc/CommandLine.h"

namespace
{
	const FName MouseSensitivityKey(TEXT("MouseSensitivity"));
	const FName StickSensitivityKey(TEXT("StickSensitivity"));
	const FName InvertYKey(TEXT("InvertY"));
	const FName FieldOfViewKey(TEXT("FieldOfView"));
	const FName ShowReticleKey(TEXT("ShowReticle"));
	const FName CameraShakeKey(TEXT("CameraShake"));
	const FName HitPauseKey(TEXT("HitPause"));
	const FName ShowBruisesKey(TEXT("ShowBruises"));
	const FName MasterVolumeKey(TEXT("MasterVolume"));
	const FName PauseOnFocusLossKey(TEXT("PauseOnFocusLoss"));
	const FName ToggleBlockKey(TEXT("ToggleBlock"));
	const FName ToggleSprintKey(TEXT("ToggleSprint"));
	const FName GraphicsQualityKey(TEXT("GraphicsQuality"));
	const FName WindowModeKey(TEXT("WindowMode"));
	const FName VSyncKey(TEXT("VSync"));
	const FName FrameRateCapKey(TEXT("FrameRateCap"));

	FCSSettingRow NumberRow(FName Key, const TCHAR* Label, float Min, float Max, float Step, float Default, const TCHAR* Group = TEXT("Look"))
	{
		FCSSettingRow Row;
		Row.Key = Key;
		Row.Label = Label;
		Row.Group = Group;
		Row.Min = Min;
		Row.Max = Max;
		Row.Step = Step;
		Row.Default = Default;
		return Row;
	}

	FCSSettingRow SwitchRow(FName Key, const TCHAR* Label, bool bDefault, const TCHAR* Group = TEXT("Look"))
	{
		FCSSettingRow Row;
		Row.Key = Key;
		Row.Label = Label;
		Row.Group = Group;
		Row.bIsBool = true;
		Row.Min = 0.f;
		Row.Max = 1.f;
		Row.Step = 1.f;
		Row.Default = bDefault ? 1.f : 0.f;
		return Row;
	}

	FCSSettingRow SettingChoiceRow(FName Key, const TCHAR* Label, TArray<FString> Choices, int32 Default, const TCHAR* Group)
	{
		FCSSettingRow Row = NumberRow(Key, Label, 0.f, float(FMath::Max(Choices.Num() - 1, 0)), 1.f, float(Default), Group);
		Row.Choices = MoveTemp(Choices);
		return Row;
	}

	/** What Update stores: the value clamped to the row and rounded to its step; the default when it is not a finite number. */
	float Clean(const FCSSettingRow& Row, float Value)
	{
		if (!FMath::IsFinite(Value))
		{
			return Row.Default;
		}
		if (Row.bIsBool)
		{
			return Value >= 0.5f ? 1.f : 0.f;
		}
		const float Stepped = Row.Min + FMath::RoundToFloat((Value - Row.Min) / Row.Step) * Row.Step;
		return FMath::Clamp(Stepped, Row.Min, Row.Max);
	}

	/**
	 * What a value read from the ini becomes: itself when it is a finite number inside the row's range,
	 * otherwise the default. Not clamped: text in the ini reads as 0, and clamping that would give the
	 * slowest look speed instead of the normal one.
	 */
	float Loaded(const FCSSettingRow& Row, float Value)
	{
		return FMath::IsFinite(Value) && Value >= Row.Min && Value <= Row.Max ? Value : Row.Default;
	}
}

UCSGameSettings* UCSGameSettings::Get()
{
	UCSGameSettings* Settings = GetMutableDefault<UCSGameSettings>();
	static bool bSanitized = false;
	if (!bSanitized)
	{
		// The class default object has already read the ini; a hand-edited value may be anything.
		bSanitized = true;
		Settings->Sanitize();
	}
	return Settings;
}

const TArray<FCSSettingRow>& UCSGameSettings::Rows()
{
	static const TArray<FCSSettingRow> Table = {
		NumberRow(MouseSensitivityKey, TEXT("Mouse sensitivity"), 0.1f, 5.f, 0.05f, 1.f),
		NumberRow(StickSensitivityKey, TEXT("Stick sensitivity"), 0.1f, 5.f, 0.05f, 1.f),
		SwitchRow(InvertYKey, TEXT("Invert Y"), false),
		NumberRow(FieldOfViewKey, TEXT("Field of view"), 60.f, 110.f, 1.f, BaseFieldOfView),
		SwitchRow(ShowReticleKey, TEXT("Show reticle"), true, TEXT("Display")),
		NumberRow(CameraShakeKey, TEXT("Camera shake"), 0.f, 1.f, 0.05f, 1.f, TEXT("Display")),
		NumberRow(HitPauseKey, TEXT("Hit pause"), 0.f, 1.f, 0.05f, 1.f, TEXT("Display")),
		SwitchRow(ShowBruisesKey, TEXT("Show bruises"), true, TEXT("Display")),
		SettingChoiceRow(GraphicsQualityKey, TEXT("Quality"), {TEXT("Low"), TEXT("Medium"), TEXT("High"), TEXT("Epic")}, 3, TEXT("Graphics")),
		SettingChoiceRow(WindowModeKey, TEXT("Window"), {TEXT("Fullscreen"), TEXT("Borderless"), TEXT("Windowed")}, 1, TEXT("Graphics")),
		SwitchRow(VSyncKey, TEXT("Vertical sync"), false, TEXT("Graphics")),
		SettingChoiceRow(FrameRateCapKey, TEXT("Frame rate limit"), {TEXT("Unlimited"), TEXT("30"), TEXT("60"), TEXT("120"), TEXT("144"), TEXT("240")}, 0, TEXT("Graphics")),
		NumberRow(MasterVolumeKey, TEXT("Master volume"), 0.f, 1.f, 0.05f, 1.f, TEXT("Audio")),
		SwitchRow(ToggleBlockKey, TEXT("Toggle block"), false, TEXT("Controls")),
		SwitchRow(ToggleSprintKey, TEXT("Toggle sprint"), false, TEXT("Controls")),
		SwitchRow(PauseOnFocusLossKey, TEXT("Pause when the window loses focus"), true, TEXT("Game")),
	};
	return Table;
}

const FCSSettingRow* UCSGameSettings::FindRow(FName Key)
{
	return Rows().FindByPredicate([Key](const FCSSettingRow& Row) { return Row.Key == Key; });
}

float UCSGameSettings::GetValue(FName Key) const
{
	if (Key == MouseSensitivityKey)
	{
		return MouseSensitivity;
	}
	if (Key == StickSensitivityKey)
	{
		return StickSensitivity;
	}
	if (Key == InvertYKey)
	{
		return bInvertY ? 1.f : 0.f;
	}
	if (Key == FieldOfViewKey)
	{
		return FieldOfView;
	}
	if (Key == ShowReticleKey)
	{
		return bShowReticle ? 1.f : 0.f;
	}
	if (Key == CameraShakeKey)
	{
		return CameraShake;
	}
	if (Key == HitPauseKey)
	{
		return HitPause;
	}
	if (Key == ShowBruisesKey)
	{
		return bShowBruises ? 1.f : 0.f;
	}
	if (Key == MasterVolumeKey)
	{
		return MasterVolume;
	}
	if (Key == PauseOnFocusLossKey)
	{
		return bPauseOnFocusLoss ? 1.f : 0.f;
	}
	if (Key == ToggleBlockKey)
	{
		return bToggleBlock ? 1.f : 0.f;
	}
	if (Key == ToggleSprintKey)
	{
		return bToggleSprint ? 1.f : 0.f;
	}
	if (Key == GraphicsQualityKey)
	{
		return float(GraphicsQuality);
	}
	if (Key == WindowModeKey)
	{
		return float(WindowMode);
	}
	if (Key == VSyncKey)
	{
		return bVSync ? 1.f : 0.f;
	}
	if (Key == FrameRateCapKey)
	{
		return float(FrameRateCap);
	}
	return 0.f;
}

bool UCSGameSettings::SetField(FName Key, float Value)
{
	if (Key == MouseSensitivityKey)
	{
		MouseSensitivity = Value;
	}
	else if (Key == StickSensitivityKey)
	{
		StickSensitivity = Value;
	}
	else if (Key == InvertYKey)
	{
		bInvertY = Value >= 0.5f;
	}
	else if (Key == FieldOfViewKey)
	{
		FieldOfView = Value;
	}
	else if (Key == ShowReticleKey)
	{
		bShowReticle = Value >= 0.5f;
	}
	else if (Key == CameraShakeKey)
	{
		CameraShake = Value;
	}
	else if (Key == HitPauseKey)
	{
		HitPause = Value;
	}
	else if (Key == ShowBruisesKey)
	{
		bShowBruises = Value >= 0.5f;
	}
	else if (Key == MasterVolumeKey)
	{
		MasterVolume = Value;
	}
	else if (Key == PauseOnFocusLossKey)
	{
		bPauseOnFocusLoss = Value >= 0.5f;
	}
	else if (Key == ToggleBlockKey)
	{
		bToggleBlock = Value >= 0.5f;
	}
	else if (Key == ToggleSprintKey)
	{
		bToggleSprint = Value >= 0.5f;
	}
	else if (Key == GraphicsQualityKey)
	{
		GraphicsQuality = FMath::RoundToInt(Value);
	}
	else if (Key == WindowModeKey)
	{
		WindowMode = FMath::RoundToInt(Value);
	}
	else if (Key == VSyncKey)
	{
		bVSync = Value >= 0.5f;
	}
	else if (Key == FrameRateCapKey)
	{
		FrameRateCap = FMath::RoundToInt(Value);
	}
	else
	{
		return false;
	}
	return true;
}

bool UCSGameSettings::Update(FName Key, float Value, bool bSave)
{
	const FCSSettingRow* Row = FindRow(Key);
	if (!Row)
	{
		return false;
	}
	const float Cleaned = Clean(*Row, Value);
	if (FMath::IsNearlyEqual(Cleaned, GetValue(Key), 1.e-4f))
	{
		return true;
	}
	SetField(Key, Cleaned);
	if (bSave)
	{
		Save();
	}
	else
	{
		bUnsaved = true;
	}
	OnChanged.Broadcast();
	return true;
}

void UCSGameSettings::SaveIfChanged()
{
	if (bUnsaved)
	{
		Save();
	}
}

void UCSGameSettings::Save()
{
	bUnsaved = false;
	++SaveCount;
	if (bPersist)
	{
		SaveConfig();
	}
}

void UCSGameSettings::ResetAll()
{
	bool bChanged = false;
	for (const FCSSettingRow& Row : Rows())
	{
		if (!FMath::IsNearlyEqual(GetValue(Row.Key), Row.Default, 1.e-4f))
		{
			SetField(Row.Key, Row.Default);
			bChanged = true;
		}
	}
	if (!bChanged)
	{
		return;
	}
	Save();
	OnChanged.Broadcast();
}

void UCSGameSettings::Sanitize()
{
	for (const FCSSettingRow& Row : Rows())
	{
		const float Value = GetValue(Row.Key);
		const float Cleaned = Loaded(Row, Value);
		// NaN never compares equal, so a value that is not a number is always replaced.
		if (!(Cleaned == Value))
		{
			UE_LOG(LogCombatSimulator, Warning, TEXT("Settings: %s was %g, outside its range; using the default %g."), *Row.Key.ToString(), Value, Cleaned);
			SetField(Row.Key, Cleaned);
		}
	}
	if (SettingsVersion > CurrentSettingsVersion)
	{
		// Written by a newer build (another Steam branch): its fields may mean something else, and
		// stamping our version over it would make that build migrate twice. Use it, never save it.
		UE_LOG(LogCombatSimulator, Warning, TEXT("Settings: the file is version %d, newer than this build's %d; changes are not saved."), SettingsVersion, CurrentSettingsVersion);
		bPersist = false;
		return;
	}
	// Older versions would be migrated here, one step at a time, before the stamp.
	SettingsVersion = CurrentSettingsVersion;
}

void UCSGameSettings::ApplyGraphics() const
{
	UGameUserSettings* User = GEngine ? GEngine->GetGameUserSettings() : nullptr;
	if (GIsEditor || !User)
	{
		return;
	}
	static int32 Applied[4] = {INDEX_NONE, INDEX_NONE, INDEX_NONE, INDEX_NONE};
	const int32 Now[4] = {GraphicsQuality, WindowMode, bVSync ? 1 : 0, FrameRateCap};
	if (FMemory::Memcmp(Applied, Now, sizeof(Now)) == 0)
	{
		return;
	}
	FMemory::Memcpy(Applied, Now, sizeof(Now));
	User->SetOverallScalabilityLevel(FMath::Clamp(GraphicsQuality, 0, 3));
	User->SetVSyncEnabled(bVSync);
	User->SetFrameRateLimit(FrameRateCaps[FMath::Clamp(FrameRateCap, 0, int32(UE_ARRAY_COUNT(FrameRateCaps)) - 1)]);
	const EWindowMode::Type Mode = EWindowMode::ConvertIntToWindowMode(FMath::Clamp(WindowMode, 0, 2));
	User->SetFullscreenMode(Mode);
	if (Mode != EWindowMode::Windowed)
	{
		User->SetScreenResolution(User->GetDesktopResolution());
	}
	// Command-line overrides win: a play-test, capture or start check passes -windowed and -ResX.
	User->ApplySettings(/*bCheckForCommandLineOverrides*/ true);
	UE_LOG(LogCombatSimulator, Log, TEXT("Settings: graphics quality %d, window mode %d, vsync %d, frame rate limit %g"),
		GraphicsQuality, WindowMode, bVSync ? 1 : 0, FrameRateCaps[FMath::Clamp(FrameRateCap, 0, int32(UE_ARRAY_COUNT(FrameRateCaps)) - 1)]);
}
