#include "clipboard.h"

#include "orz/geom.h"

#include <wx/image.h>
#include <wx/clipbrd.h>
#include <boost/scoped_array.hpp>
#include <limits>

namespace App
{
	using namespace Geom;

	bool ImageToClipboard(std::shared_ptr<Img::Image> source, Img::Properties props)
	{
		if (!source.get()) return false;
		if (source->IsFinished() == false) return false;

		Geom::SizeInt size(source->GetSize());
		Img::Surface::Ptr surface = source->CurrentSurface();
		if (surface == 0)
			return false;

		if (!wxTheClipboard->Open())
		{
			return false;
		}

		{
			unsigned char* rgb = nullptr;
			unsigned char* alpha = nullptr;
			try
			{
				if (size.Width <= 0 || size.Height <= 0)
				{
					wxTheClipboard->Close();
					return false;
				}

				const size_t width = static_cast<size_t>(size.Width);
				const size_t height = static_cast<size_t>(size.Height);
				const size_t maxSize = std::numeric_limits<size_t>::max();
				if (width > maxSize / height)
				{
					wxTheClipboard->Close();
					return false;
				}
				const size_t pixelCount = width * height;
				if (pixelCount > maxSize / 3 || pixelCount > maxSize / 4)
				{
					wxTheClipboard->Close();
					return false;
				}

				// TODO: Handle rotation
				rgb = static_cast<unsigned char*>(malloc(pixelCount * 3));
				if (rgb == nullptr)
				{
					wxTheClipboard->Close();
					return false;
				}
				if (HasAlpha(surface->GetFormat()))
				{
					alpha = static_cast<unsigned char*>(malloc(pixelCount));
					if (alpha == nullptr)
					{
						free(rgb);
						wxTheClipboard->Close();
						return false;
					}
				}

				auto prgb = rgb;
				auto palpha = alpha;

				// wxWidgets wants the data split into RGB and alpha. This isn't very efficient, but not much to do other than hacking wxWidgets
				boost::scoped_array<uint8_t> pBuf(new uint8_t[width * 4]);
				for (auto y = 0; y < size.Height; y++) {
					auto iidx = 0;
					surface->CopyRectToBuffer(
						pBuf.get(),
						size.Width * 4,
						RectInt(PointInt(0, y), SizeInt(size.Width, 1)),
						props.BackgroundColor,
						props.Brightness,
						props.Contrast,
						props.Gamma, false);
					for (auto x = 0; x < size.Width; x++)
					{
						auto r = pBuf[iidx++];
						auto g = pBuf[iidx++];
						auto b = pBuf[iidx++];
						auto a = pBuf[iidx++];
						*prgb++ = b;
						*prgb++ = g;
						*prgb++ = r;
						if (palpha != nullptr)
						{
							*palpha++ = a;
						}
					}
				}
				wxImage img({ size.Width, size.Height }, rgb, alpha, false);
				rgb = nullptr;
				alpha = nullptr;

				wxTheClipboard->SetData(new wxBitmapDataObject(img));

			}
			catch (...)
			{
				wxTheClipboard->Close();
				if (rgb != nullptr)
				{
					free(rgb);
				}
				if (alpha != nullptr)
				{
					free(alpha);
				}
				throw;
			}

			wxTheClipboard->Close();
		}
		return true;
	}
}