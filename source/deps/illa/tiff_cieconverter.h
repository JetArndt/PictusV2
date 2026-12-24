#ifndef TIFF_CIECONVERTER_H
#define TIFF_CIECONVERTER_H

#include "tiff_converter.h"
#include <vector>

namespace Img {
	class TiffCieConverter:public TiffDataConverter {
	public:
		~TiffCieConverter() override;
	private:
		void PerformCreate() override;
		uint8_t* PerformRequestDestinationBuffer(size_t bytes) override;
		uint8_t* PerformReleaseDestinationBuffer(unsigned int widthInPixels, size_t bytesUsed, size_t* expandedSize) override;

		typedef std::vector<uint8_t> ByteArray;
		ByteArray					m_buffer;
		TIFFCIELabToRGB*			m_cieToRgb = nullptr;
	};
}

#endif
