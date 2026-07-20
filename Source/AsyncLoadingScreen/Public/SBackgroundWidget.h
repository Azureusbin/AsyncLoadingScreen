/************************************************************************************
 *																					*
 * Copyright (C) 2020 Truong Bui.													*
 * Website:	https://github.com/truong-bui/AsyncLoadingScreen						*
 * Licensed under the MIT License. See 'LICENSE' file for full license information. *
 *																					*
 ************************************************************************************/

#pragma once

#include "LoadingScreenSettings.h"
#include "Widgets/SCompoundWidget.h"

struct FBackgroundSettings;
class FDeferredCleanupSlateBrush;

/**
 * Background widget
 */
class SBackgroundWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SBackgroundWidget) {}

	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, const FBackgroundSettings& Settings);

	void UpdateStyle(const FBackgroundSettings& Settings);

	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle,
		bool bParentEnabled) const override;

private:
	bool bUseImgSeq = false;
	TSharedRef<SWidget> BackgroundImage = SNullWidget::NullWidget;
	mutable float Interval = 3.0f;
	mutable float TotalDeltaTime = 0.0f;
	mutable int32 ImageIndex = 0;

	TArray<TSharedPtr<FDeferredCleanupSlateBrush>> ImageBrushList;
};
