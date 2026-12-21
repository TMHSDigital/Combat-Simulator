#pragma once

#include "CoreMinimal.h"

/**
 * The game's screens share one look (issue #217): the site's palette, taken from the game itself (the
 * sky, the grid floor, the dummy's orange). New screens use these; the pause screen and weapon menu
 * move to them when Phase 1 rebuilds them from the approved mockups.
 */
struct COMBATSIMULATOR_API FCSStyle
{
	/** The dummy's orange, #E8904C: the one accent. */
	static FLinearColor Accent();
	/** The page behind panels, #101316. */
	static FLinearColor Background();
	/** A panel, #171B1F. */
	static FLinearColor Panel();
	/** Lines and borders, #2C333A. */
	static FLinearColor Line();
	/** Text, #E6E9EC. */
	static FLinearColor Text();
	/** Quiet text, #98A2AB. */
	static FLinearColor Muted();
};
