/************************************************************************************
 *																					*
 * Copyright (C) 2020 Truong Bui.													*
 * Website:	https://github.com/truong-bui/AsyncLoadingScreen						*
 * Licensed under the MIT License. See 'LICENSE' file for full license information. *
 *																					*
 ************************************************************************************/

#include "SBackgroundWidget.h"
#include "LoadingScreenSettings.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBorder.h"
#include "Engine/Texture2D.h"
#include "AsyncLoadingScreenLibrary.h"
#include "AsyncLoadingScreen.h"

void SBackgroundWidget::Construct(const FArguments& InArgs, const FBackgroundSettings& Settings)
{
	UpdateStyle(Settings);

	TSharedPtr<FDeferredCleanupSlateBrush> ImageBrush;
	if (ImageBrushList.IsValidIndex(ImageIndex))
	{
		ImageBrush = ImageBrushList[ImageIndex];
	}

	ChildSlot
	[
		SNew(SBorder)
		.HAlign(HAlign_Fill)
		.VAlign(VAlign_Fill)
		.Padding(Settings.Padding)
		.BorderBackgroundColor(Settings.BackgroundColor)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		[
			SNew(SScaleBox)
			.Stretch(Settings.ImageStretch)
			[
				BackgroundImage = SNew(SImage)
				.Image(ImageBrush.IsValid() ? ImageBrush->GetSlateBrush() : nullptr)
			]
		]
	];

	EVisibility BGVisibility = ImageBrushList.Num() > 0 ? EVisibility::Visible : EVisibility::Collapsed;
	BackgroundImage->SetVisibility(BGVisibility);
}

void SBackgroundWidget::UpdateStyle(const FBackgroundSettings& Settings)
{
	bUseImgSeq = Settings.bUseImgSeq;
	Interval = Settings.Interval;

	FAsyncLoadingScreenModule& LoadingScreenModule = FAsyncLoadingScreenModule::Get();

	if (Settings.Images.Num() == 0)
		return;

	for (int32 idx = 0; idx < Settings.Images.Num(); idx++)
	{
		// Load background from settings
		UTexture2D* LoadingImage = nullptr;
		FSoftObjectPath ImageAsset = Settings.Images[idx];
		UObject* ImageObject = ImageAsset.TryLoad();
		LoadingImage = Cast<UTexture2D>(ImageObject);

		// If IsPreloadBackgroundImagesEnabled is enabled, load from images array
		if (LoadingScreenModule.IsPreloadBackgroundImagesEnabled())
		{
			TArray<UTexture2D*> BackgroundImages = LoadingScreenModule.GetBackgroundImages();
			if (!BackgroundImages.IsEmpty() && BackgroundImages.IsValidIndex(idx))
			{
				LoadingImage = BackgroundImages[idx];
			}
		}

		if (LoadingImage)
		{
			ImageBrushList.Add(FDeferredCleanupSlateBrush::CreateBrush(LoadingImage));
		}
	}

	ImageIndex = Settings.bRandom ? FMath::RandRange(0, Settings.Images.Num() - 1) : 0;

	if (!bUseImgSeq)
	{
		if (Settings.bSetDisplayBackgroundManually == true)
		{
			if (Settings.Images.IsValidIndex(UAsyncLoadingScreenLibrary::GetDisplayBackgroundIndex()))
			{
				ImageIndex = UAsyncLoadingScreenLibrary::GetDisplayBackgroundIndex();
			}
		}
	}

	if (BackgroundImage != SNullWidget::NullWidget)
	{
		StaticCastSharedRef<SImage>(BackgroundImage)->SetImage(ImageBrushList[ImageIndex].IsValid() ? ImageBrushList[ImageIndex]->GetSlateBrush() : nullptr);
		EVisibility BGVisibility = ImageBrushList.Num() > 0 ? EVisibility::Visible : EVisibility::Collapsed;
		BackgroundImage->SetVisibility(BGVisibility);
	}
}

int32 SBackgroundWidget::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
                                 const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId,
                                 const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	if (bUseImgSeq)
	{
		TotalDeltaTime += Args.GetDeltaTime();

		if (TotalDeltaTime >= Interval)
		{
			if (ImageBrushList.Num() > 1)
			{
				ImageIndex++;

				if (ImageIndex >= ImageBrushList.Num())
				{
					ImageIndex = 0;
				}
				else if (ImageIndex < 0)
				{
					ImageIndex = ImageBrushList.Num() - 1;
				}

				StaticCastSharedRef<SImage>(BackgroundImage)->SetImage(ImageBrushList[ImageIndex].IsValid() ? ImageBrushList[ImageIndex]->GetSlateBrush() : nullptr);
			}

			TotalDeltaTime = 0.0f;
		}
	}

	return SCompoundWidget::OnPaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
}
