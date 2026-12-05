#pragma once

namespace grimoire::collections
{
	enum class ImageFormat
	{
		PNG,
		JPEG,
		WEBP
	};

	struct ImageAsset
	{
		ImageFormat format;
	};
}