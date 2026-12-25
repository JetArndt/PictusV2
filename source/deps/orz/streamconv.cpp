#include "streamconv.h"
#include "exception.h"
#include "rust_orz.h"

namespace Util {
	void StreamConverter::AddByte(const uint8_t b) {
		m_source.push_back(b);
	}

	bool StreamConverter::AddBytes(const uint8_t* pBuf, size_t bufSize) {
		if (!pBuf) {
			return false;
		}

		m_source.insert(m_source.end(), pBuf, pBuf + bufSize);
		return true;
	}

	const uint8_t* StreamConverter::SourceData() const {
		if (m_source.empty()) {
			return nullptr;
		}
		return m_source.data();
	}

	int StreamConverter::GetWord() {
		int32_t word = 0;
		if (pictus_stream_get_word(
				SourceData(),
				m_source.size(),
				&m_readIndex,
				&m_srcPos,
				m_wordSize,
				0,
				&word) == 0) {
			DO_THROW(Err::CriticalError, "Out of data!");
		}
		return word;
	}

	int StreamConverter::GetWordMsbToLsb() {
		int32_t word = 0;
		if (pictus_stream_get_word(
				SourceData(),
				m_source.size(),
				&m_readIndex,
				&m_srcPos,
				m_wordSize,
				1,
				&word) == 0) {
			DO_THROW(Err::CriticalError, "Out of data!");
		}
		return word;
	}

	bool StreamConverter::GetWordsAsByte(uint8_t* pDest, size_t num) {
		if (!pDest) {
			return false;
		}
		if (pictus_stream_get_words_as_bytes(
				SourceData(),
				m_source.size(),
				&m_readIndex,
				&m_srcPos,
				m_wordSize,
				0,
				pDest,
				num) == 0) {
			DO_THROW(Err::CriticalError, "Out of data!");
		}
		return true;
	}

	bool StreamConverter::GetWordsAsByteMsbToLsb(uint8_t* pDest, size_t num) {
		if (!pDest) {
			return false;
		}
		if (pictus_stream_get_words_as_bytes(
				SourceData(),
				m_source.size(),
				&m_readIndex,
				&m_srcPos,
				m_wordSize,
				1,
				pDest,
				num) == 0) {
			DO_THROW(Err::CriticalError, "Out of data!");
		}
		return true;
	}

	unsigned int StreamConverter::CurrentWordSize() const {
		return m_wordSize;
	}

	void StreamConverter::ChangeWordSize(unsigned int newBitCount) {
		m_wordSize = newBitCount;
	}

	bool StreamConverter::IsWordsLeft() const {
		return pictus_stream_is_words_left(
			m_source.size(),
			m_readIndex,
			m_srcPos,
			m_wordSize) != 0;
	}

	StreamConverter::StreamConverter(uint8_t destBitCount):
		m_wordSize(destBitCount)
	{}
}
