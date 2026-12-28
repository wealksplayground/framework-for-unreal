// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Internationalization/Internationalization.h"

/** Keeps the culture of the editor, because the language of the game changes it too, and puts it back when the sample ends. */
class FWPEditorCulture
{
public:
	void Backup()
	{
		FInternationalization::Get().BackupCultureState(Snapshot);
	}

	/** Outside the editor the language stays, like in any game. */
	void Restore()
	{
		if (GIsEditor)
		{
			FInternationalization::Get().RestoreCultureState(Snapshot);
		}
	}

private:
	FInternationalization::FCultureStateSnapshot Snapshot;
};
