/************************************************************************************
 *																					*
 * Copyright (C) 2020 Truong Bui.													*
 * Website:	https://github.com/truong-bui/AsyncLoadingScreen						*
 * Licensed under the MIT License. See 'LICENSE' file for full license information. *
 *																					*
 ************************************************************************************/

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "MoviePlayer.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Styling/SlateBrush.h"
#include "Framework/Text/TextLayout.h"
#include "LoadingScreenSettings.generated.h"


/** 异步加载画面布局 */
UENUM(BlueprintType)
enum class EAsyncLoadingScreenLayout : uint8
{
	/** 经典布局：简洁通用，加载和提示组件可位于底部或顶部 */
	ALSL_Classic UMETA(DisplayName = "经典布局"),
	/** 居中布局：加载组件位于屏幕中央，提示组件可位于底部或顶部，适合以加载图标为主的设计 */
	ALSL_Center UMETA(DisplayName = "居中布局"),
	/** 信箱布局：顶部和底部各有一个边框，加载组件可在顶部，提示在底部，反之亦然 */
	 ALSL_Letterbox UMETA(DisplayName = "信箱布局"),
	/** 侧边栏布局：屏幕左侧或右侧有垂直边框，适合长段落叙事文本 */
	 ALSL_Sidebar UMETA(DisplayName = "侧边栏布局"),
	/** 双侧边栏布局：类似侧边栏但在屏幕左右两侧各有一个垂直边框，适合长段落叙事文本 */
	 ALSL_DualSidebar UMETA(DisplayName = "双侧边栏布局")
};

/** 加载图标类型 */
UENUM(BlueprintType)
enum class ELoadingIconType : uint8
{
	/** SThrobber 跳动圆点组件 */
	LIT_Throbber UMETA(DisplayName = "跳动圆点"),
	/** SCircularThrobber 环形跳动组件 */
	LIT_CircularThrobber UMETA(DisplayName = "环形跳动"),
	/** 序列帧动画图片 */
	LIT_ImageSequence UMETA(DisplayName = "图片序列")
};

/** 加载组件排列方向 */
UENUM(BlueprintType)
enum class ELoadingWidgetType : uint8
{
	/** 水平排列 */
	LWT_Horizontal UMETA(DisplayName = "水平"),
	/** 垂直排列 */
	LWT_Vertical UMETA(DisplayName = "垂直"),
};

/** 组件对齐设置 */
USTRUCT(BlueprintType)
struct FWidgetAlignment
{
	GENERATED_BODY()
	/** 水平对齐 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "对齐设置")
	TEnumAsByte<EHorizontalAlignment> HorizontalAlignment = EHorizontalAlignment::HAlign_Center;

	/** 垂直对齐 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "对齐设置")
	TEnumAsByte<EVerticalAlignment> VerticalAlignment = EVerticalAlignment::VAlign_Center;
};

// 文本外观设置
USTRUCT(BlueprintType)
struct FTextAppearance
{
	GENERATED_BODY()

	/** 文本颜色与透明度 */
	UPROPERTY(BlueprintReadWrite, Config, EditAnywhere, Category = "文本外观")
	FSlateColor ColorAndOpacity = FSlateColor(FLinearColor::White);

	/** 字体 */
	UPROPERTY(BlueprintReadWrite, Config, EditAnywhere, Category = "文本外观")
	FSlateFontInfo Font;

	/** 阴影偏移（像素） */
	UPROPERTY(BlueprintReadWrite, Config, EditAnywhere, Category = "文本外观")
	FVector2D ShadowOffset = FVector2D::ZeroVector;

	/** 阴影颜色与透明度 */
	UPROPERTY(BlueprintReadWrite, Config, EditAnywhere, Category = "文本外观")
	FLinearColor ShadowColorAndOpacity = FLinearColor::White;

	/** 文本对齐方式 */
	UPROPERTY(BlueprintReadWrite, Config, EditAnywhere, Category = "文本外观")
	TEnumAsByte <ETextJustify::Type> Justification = ETextJustify::Left;
};

USTRUCT(BlueprintType)
struct FThrobberSettings
{
	GENERATED_BODY()

	/** 跳动块数量 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "外观", meta = (ClampMin = "1", ClampMax = "25", UIMin = "1", UIMax = "25"))
	int32 NumberOfPieces = 3;

	/** 水平方向动画 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "外观")
	bool bAnimateHorizontally = true;

	/** 垂直方向动画 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "外观")
	bool bAnimateVertically = true;

	/** 透明度动画 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "外观")
	bool bAnimateOpacity = true;

	/** 跳动块使用的图片 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "外观")
	FSlateBrush Image;
};

USTRUCT(BlueprintType)
struct FCircularThrobberSettings
{
	GENERATED_BODY()

	/** 环形块数量 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "外观", meta = (ClampMin = "1", ClampMax = "25", UIMin = "1", UIMax = "25"))
	int32 NumberOfPieces = 6;

	/** 完整旋转一圈的时间（秒） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "外观", meta = (ClampMin = "0", UIMin = "0"))
	float Period = 0.75f;

	/** 环形半径。若为 Canvas Panel 子组件，需启用"Size to Content"选项才能设置半径 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "外观")
	float Radius = 64.0f;

	/** 环形块使用的图片 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "外观")
	FSlateBrush Image;
};

USTRUCT(BlueprintType)
struct FImageSequenceSettings
{
	GENERATED_BODY()

	/** 动画序列帧图片数组 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	TArray<TObjectPtr<UTexture2D>> Images;

	/** 图片缩放 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FVector2D Scale = FVector2D(1.0f, 1.0f);

	/** 图片切换间隔（秒），值越小动画越快，0 表示每帧更新 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置", meta = (UIMax = 1.00, UIMin = 0.00, ClampMin = "0", ClampMax = "1"))
	float Interval = 0.05f;

	/** 反向播放序列帧 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	bool bPlayReverse = false;
};

/** 加载画面背景组件 */
USTRUCT(BlueprintType)
struct ASYNCLOADINGSCREEN_API FBackgroundSettings
{
	GENERATED_BODY()

	/** 轮播背景图片 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景", meta = (DisplayName = "轮播背景图片"))
	uint8 bUseImgSeq : 1 = false;

	/** 加载时随机显示的背景图片 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景", meta = (AllowedClasses = "/Script/Engine.Texture2D"))
	TArray<FSoftObjectPath> Images;

	/** 图片切换间隔（秒） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景",
		meta = (EditConditionHides, EditCondition = "bUseImgSeq", UIMax = 30.00, UIMin = 0.00, ClampMin = "0", ClampMax = "30"))
	float Interval = 3.0f;

	/** 随机背景图 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景")
	uint8 bRandom : 1 = false;

	/** 图片缩放类型 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景")
	TEnumAsByte<EStretch::Type> ImageStretch = EStretch::ScaleToFit;

	/** 边框与内容之间的间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景")
	FMargin Padding;

	/** 背景颜色（无图片或间距为 0 时不可见） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景")
	FLinearColor BackgroundColor = FLinearColor::Black;

	/** 手动指定背景图索引。开启后需在蓝图 OpenLevel 前调用 SetDisplayBackgroundIndex，索引无效则随机显示 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "背景")
	bool bSetDisplayBackgroundManually = false;
};

/** 加载组件设置 */
USTRUCT(BlueprintType)
struct ASYNCLOADINGSCREEN_API FLoadingWidgetSettings
{
	GENERATED_BODY()

	FLoadingWidgetSettings();

	/** 加载图标类型 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	ELoadingIconType LoadingIconType = ELoadingIconType::LIT_CircularThrobber;

	/** 加载组件排列方向 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	ELoadingWidgetType LoadingWidgetType = ELoadingWidgetType::LWT_Horizontal;

	/** 加载图标的变换位移 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FVector2D TransformTranslation = FVector2D(0.0f, 0.0f);

	/** 加载图标的变换缩放（负值可翻转） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FVector2D TransformScale = FVector2D(1.0f, 1.0f);

	/** 加载图标的变换中心点（归一化局部坐标） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FVector2D TransformPivot = FVector2D(0.5f, 0.5f);

	/** 加载图标旁显示的文本 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FText LoadingText;

	/** 加载文本在图标右侧（仅水平排列时有效） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	bool bLoadingTextRightPosition = true;

	/** 加载文本在图标上方（仅垂直排列时有效） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	bool bLoadingTextTopPosition = true;

	/** 加载文本外观设置 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FTextAppearance Appearance;

	/** 跳动圆点设置（仅选择"跳动圆点"图标类型时有效） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FThrobberSettings ThrobberSettings;

	/** 环形跳动设置（仅选择"环形跳动"图标类型时有效） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FCircularThrobberSettings CircularThrobberSettings;

	/** 图片序列设置（仅选择"图片序列"图标类型时有效） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载组件设置")
	FImageSequenceSettings ImageSequenceSettings;

	/** 加载文本对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "加载组件设置")
	FWidgetAlignment TextAlignment;

	/** 加载图标对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "加载组件设置")
	FWidgetAlignment LoadingIconAlignment;

	/** 加载文本与图标之间的间距 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "加载组件设置")
	float Space = 1.0f;

	/** 加载完成后隐藏加载组件 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "加载组件设置")
	bool bHideLoadingWidgetWhenCompletes = false;
};


/** 提示文本设置 */
USTRUCT(BlueprintType)
struct ASYNCLOADINGSCREEN_API FTipSettings
{
	GENERATED_BODY()

	/** 加载时随机显示的提示文本 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "提示文本设置", meta = (MultiLine = true))
	TArray<FText> TipText;

	// Interval time (in seconds) to randomly update the tip text, a value less than or equal to 0 will not update the tip text.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "提示文本设置")
	float UpdateInterval = 0.0f;

	/** 提示文本外观设置 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "提示文本设置")
	FTextAppearance Appearance;

	/** 提示文本自动换行的宽度 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "提示文本设置")
	float TipWrapAt = 0.0f;

	/** 手动指定提示文本索引。开启后需在蓝图 OpenLevel 前调用 SetDisplayTipTextIndex，索引无效则随机显示 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "提示文本设置")
	bool bSetDisplayTipTextManually = false;
};

/** 加载完成时显示的文本设置（需开启"显示加载完成文本"） */
USTRUCT(BlueprintType)
struct ASYNCLOADINGSCREEN_API FLoadingCompleteTextSettings
{
	GENERATED_BODY()

	/** 加载完成时显示的文本 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载完成文本设置")
	FText LoadingCompleteText;

	/** 文本外观设置 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载完成文本设置")
	FTextAppearance Appearance;

	/** 文本对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "加载完成文本设置")
	FWidgetAlignment Alignment;

	/** 文本间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载完成文本设置")
	FMargin Padding;

	/** 淡入淡出动画 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载完成文本设置")
	bool bFadeInOutAnim = true;

	/** 动画速度 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载完成文本设置", meta = (UIMax = 10.00, UIMin = 0.00, ClampMin = "0", ClampMax = "10"))
	float AnimationSpeed = 1.0f;
};

/** 加载画面设置 */
USTRUCT(BlueprintType)
struct ASYNCLOADINGSCREEN_API FALoadingScreenSettings
{
	GENERATED_BODY()

	/** 加载画面最小显示时间（秒），-1 表示无最小时间 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	float MinimumLoadingScreenDisplayTime = -1;

	/** 加载完成后延迟关闭的秒数。大于 0 时加载画面会在加载完成后额外停留此秒数。设为 0（默认）禁用此功能 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float PostLoadDelay = 0.0f;

	/** 加载完成后立即关闭加载画面 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bAutoCompleteWhenLoadingCompletes = true;

	/** 加载完成后可通过点击跳过影片 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bMoviesAreSkippable = true;

	/**
	 * 影片持续播放直到手动调用 Stop。
	 * 注意：若最小显示时间 = -1，玩家可按任意键跳过；
	 * 若 >= 0，需在蓝图 BeginPlay 中调用 StopLoadingScreen（需开启"允许引擎 Tick"）
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bWaitForManualStop = false;

	/** 允许在早期启动阶段使用（不能引用任何 UObject 或引擎功能），可在支持的平台上更早开始播放影片 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bAllowInEarlyStartup = false;

	/** 游戏线程等待加载影片完成时继续执行引擎 Tick（仅适用于启动后加载画面，有一定风险） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bAllowEngineTick = false;

	/** 播放模式。注意：MT_LoopLast 模式下最后一个影片播放完后会自动开启自动完成 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	TEnumAsByte<EMoviePlaybackType> PlaybackType = EMoviePlaybackType::MT_Normal;

	/** 影片文件路径（位于 Content/Movies/ 目录）。建议格式：MP4。输入时不带扩展名，如影片为 my_movie.mp4 则输入 my_movie */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	TArray<FString> MoviePaths;

	/** 播放前随机打乱影片列表 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bShuffle = false;

	/** 手动指定播放的影片索引。开启后需在蓝图 OpenLevel 前调用 SetDisplayMovieIndex */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "影片设置")
	bool bSetDisplayMovieIndexManually = false;

	/** 显示加载画面组件（背景/提示/加载图标等）。只播放影片时关闭此选项 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	bool bShowWidgetOverlay = true;

	/**
	 * 加载完成后显示提示文本。
	 * 注意：需配合"手动停止"和"最小显示时间 = -1"使用，同时允许玩家按任意键跳过
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	bool bShowLoadingCompleteText = false;

	/** 加载完成时显示的文本设置 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	FLoadingCompleteTextSettings LoadingCompleteTextSettings;

	/** 加载画面背景组件 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	FBackgroundSettings Background;

	/** 加载画面提示文本组件 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	FTipSettings TipWidget;

	/** 加载画面加载图标组件 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	FLoadingWidgetSettings LoadingWidget;

	/** 选择加载画面布局 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "加载画面设置")
	EAsyncLoadingScreenLayout Layout = EAsyncLoadingScreenLayout::ALSL_Classic;
};

/** 经典布局设置 */
USTRUCT(BlueprintType)
struct FClassicLayoutSettings
{
	GENERATED_BODY()

	/** 组件位于底部（否则位于顶部） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "经典布局")
	bool bIsWidgetAtBottom = true;

	/** 加载图标位于左侧 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "经典布局")
	bool bIsLoadingWidgetAtLeft = true;

	/** 加载组件与提示之间的间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "经典布局")
	float Space = 1.0f;

	/** 提示文本对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "经典布局")
	FWidgetAlignment TipAlignment;

	/** 边框水平对齐 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "经典布局")
	TEnumAsByte<EHorizontalAlignment> BorderHorizontalAlignment = EHorizontalAlignment::HAlign_Fill;

	/** 边框与内容之间的间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "经典布局")
	FMargin BorderPadding;

	/** 边框背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "经典布局")
	FSlateBrush BorderBackground;
};

/** 居中布局设置 */
USTRUCT(BlueprintType)
struct FCenterLayoutSettings
{
	GENERATED_BODY()

	/** 提示文本位于底部 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "居中布局")
	bool bIsTipAtBottom = true;

	/** 提示文本对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "居中布局")
	FWidgetAlignment TipAlignment;

	/** 边框水平对齐 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "居中布局")
	TEnumAsByte<EHorizontalAlignment> BorderHorizontalAlignment = EHorizontalAlignment::HAlign_Fill;

	/** 边框垂直偏移（根据提示位置偏移到顶部或底部） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "居中布局")
	float BorderVerticalOffset = 0.0f;

	/** 边框与提示之间的间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "居中布局")
	FMargin BorderPadding;

	/** 提示区域背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "居中布局")
	FSlateBrush BorderBackground;
};

/** 信箱布局设置 */
USTRUCT(BlueprintType)
struct FLetterboxLayoutSettings
{
	GENERATED_BODY()

	/** 加载组件位于顶部 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "信箱布局")
	bool bIsLoadingWidgetAtTop = true;

	/** 提示文本对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "信箱布局")
	FWidgetAlignment TipAlignment;

	/** 加载组件对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "信箱布局")
	FWidgetAlignment LoadingWidgetAlignment;

	/** 顶部边框水平对齐 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "信箱布局")
	TEnumAsByte<EHorizontalAlignment> TopBorderHorizontalAlignment = EHorizontalAlignment::HAlign_Fill;

	/** 底部边框水平对齐 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "信箱布局")
	TEnumAsByte<EHorizontalAlignment> BottomBorderHorizontalAlignment = EHorizontalAlignment::HAlign_Fill;

	/** 顶部边框与内容间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "信箱布局")
	FMargin TopBorderPadding;

	/** 底部边框与内容间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "信箱布局")
	FMargin BottomBorderPadding;

	/** 顶部边框背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "信箱布局")
	FSlateBrush TopBorderBackground;

	/** 底部边框背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "信箱布局")
	FSlateBrush BottomBorderBackground;
};

/** 侧边栏布局设置 */
USTRUCT(BlueprintType)
struct FSidebarLayoutSettings
{
	GENERATED_BODY()

	/** 组件位于右侧（否则位于左侧） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	bool bIsWidgetAtRight = true;

	/** 加载图标位于上方 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	bool bIsLoadingWidgetAtTop = true;

	/** 加载组件与提示之间的间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	float Space = 1.0f;

	/** 包含加载/提示组件的垂直框对齐方式 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	TEnumAsByte<EVerticalAlignment> VerticalAlignment = EVerticalAlignment::VAlign_Center;

	/** 加载组件对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "侧边栏布局")
	FWidgetAlignment LoadingWidgetAlignment;

	/** 提示文本对齐方式 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "侧边栏布局")
	FWidgetAlignment TipAlignment;

	/** 边框垂直对齐 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	TEnumAsByte<EVerticalAlignment> BorderVerticalAlignment = EVerticalAlignment::VAlign_Fill;

	/** 边框水平偏移（根据组件位于左侧或右侧偏移） */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	float BorderHorizontalOffset = 0.0f;

	/** 边框与内容间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	FMargin BorderPadding;

	/** 边框背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "侧边栏布局")
	FSlateBrush BorderBackground;
};

/** 双侧边栏布局设置 */
USTRUCT(BlueprintType)
struct FDualSidebarLayoutSettings
{
	GENERATED_BODY()

	/** 加载图标在右侧边框 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	bool bIsLoadingWidgetAtRight = true;

	/** 左侧组件垂直对齐 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	TEnumAsByte<EVerticalAlignment> LeftVerticalAlignment = EVerticalAlignment::VAlign_Center;

	/** 右侧组件垂直对齐 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	TEnumAsByte<EVerticalAlignment> RightVerticalAlignment = EVerticalAlignment::VAlign_Center;

	/** 左侧边框垂直对齐 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	TEnumAsByte<EVerticalAlignment> LeftBorderVerticalAlignment = EVerticalAlignment::VAlign_Fill;

	/** 右侧边框垂直对齐 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	TEnumAsByte<EVerticalAlignment> RightBorderVerticalAlignment = EVerticalAlignment::VAlign_Fill;

	/** 左侧边框与内容间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	FMargin LeftBorderPadding;

	/** 右侧边框与内容间距 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	FMargin RightBorderPadding;

	/** 左侧边框背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	FSlateBrush LeftBorderBackground;

	/** 右侧边框背景外观 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "双侧边栏布局")
	FSlateBrush RightBorderBackground;
};

/** 异步加载画面设置 */
UCLASS(Config = "Game", defaultconfig, meta = (DisplayName = "异步加载画面"))
class ASYNCLOADINGSCREEN_API ULoadingScreenSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	ULoadingScreenSettings(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * 启动时预加载所有背景图片。
	 * 解决独立运行/启动模式中背景图片加载过晚导致缩放错误的问题。
	 * 打包游戏通常无此问题。如无此问题建议关闭以节省内存。
	 * 可通过蓝图 RemovePreloadedBackgroundImages 手动清除，
	 * 之后调用 PreloadBackgroundImages 重新加载。
	 * 注意：在 OpenLevel 前调用 PreloadBackgroundImages。
	 */
	UPROPERTY(Config, EditAnywhere, Category = "通用")
	bool bPreloadBackgroundImages = false;

	/** 首次打开游戏时的启动加载画面（可设置工作室 Logo 影片） */
	UPROPERTY(Config, EditAnywhere, Category = "通用")
	FALoadingScreenSettings StartupLoadingScreen;

	/** 打开新关卡时的默认加载画面 */
	UPROPERTY(Config, EditAnywhere, Category = "通用")
	FALoadingScreenSettings DefaultLoadingScreen;

	/** 经典布局设置 */
	UPROPERTY(Config, EditAnywhere, Category = "布局")
	FClassicLayoutSettings Classic;

	/** 居中布局设置 */
	UPROPERTY(Config, EditAnywhere, Category = "布局")
	FCenterLayoutSettings Center;

	/** 信箱布局设置 */
	UPROPERTY(Config, EditAnywhere, Category = "布局")
	FLetterboxLayoutSettings Letterbox;

	/** 侧边栏布局设置 */
	UPROPERTY(Config, EditAnywhere, Category = "布局")
	FSidebarLayoutSettings Sidebar;

	/** 双侧边栏布局设置 */
	UPROPERTY(Config, EditAnywhere, Category = "布局")
	FDualSidebarLayoutSettings DualSidebar;

};
