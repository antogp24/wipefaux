#include "lzss.h"

#define LZSS_INDEX_BIT_COUNT  13
#define LZSS_LENGTH_BIT_COUNT 4
#define LZSS_WINDOW_SIZE (1 << LZSS_INDEX_BIT_COUNT)
#define LZSS_BREAK_EVEN ((1 + LZSS_INDEX_BIT_COUNT + LZSS_LENGTH_BIT_COUNT) / 9)
#define LZSS_END_OF_STREAM 0
#define LZSS_MOD_WINDOW(position) ((position) & (LZSS_WINDOW_SIZE - 1))

void lzss_decompress_data(unsigned char *restrict input_data, unsigned char *restrict output_data)
{
	unsigned char window[LZSS_WINDOW_SIZE];
	short inBfile_rack = 0;
	unsigned char inBfile_mask = 0x80;
	short current_position = 1;

	for (;;) {
		if (inBfile_mask == 0x80) {
			inBfile_rack = (short)*input_data++;
		}

		short value = inBfile_rack & inBfile_mask;
		inBfile_mask >>= 1;
		if (inBfile_mask == 0) {
			inBfile_mask = 0x80;
		}

		unsigned long mask;
		unsigned long return_value;
		if (value) {
			mask = 1L << (8 - 1);
			return_value = 0;
			while (mask != 0) {
				if (inBfile_mask == 0x80) {
					inBfile_rack = (short)*input_data++;
				}

				if (inBfile_rack & inBfile_mask) {
					return_value |= mask;
				}
				mask >>= 1;
				inBfile_mask >>= 1;

				if (inBfile_mask == 0) {
					inBfile_mask = 0x80;
				}
			}
			unsigned char cc = (unsigned char)return_value;
			*output_data++ = cc;
			window[current_position] = cc;
			current_position = LZSS_MOD_WINDOW(current_position + 1);
		} else {
			mask = 1L << (LZSS_INDEX_BIT_COUNT - 1);
			return_value = 0;
			while (mask != 0) {
				if (inBfile_mask == 0x80) {
					inBfile_rack = (short)*input_data++;
				}

				if (inBfile_rack & inBfile_mask) {
					return_value |= mask;
				}
				mask >>= 1;
				inBfile_mask >>= 1;

				if (inBfile_mask == 0) {
					inBfile_mask = 0x80;
				}
			}
			short match_position = (short)return_value;

			if (match_position == LZSS_END_OF_STREAM) {
				break;
			}

			mask = 1L << (LZSS_LENGTH_BIT_COUNT - 1);
			return_value = 0;
			while (mask != 0) {
				if (inBfile_mask == 0x80) {
					inBfile_rack = (short)*input_data++;
				}

				if (inBfile_rack & inBfile_mask) {
					return_value |= mask;
				}
				mask >>= 1;
				inBfile_mask >>= 1;

				if (inBfile_mask == 0) {
					inBfile_mask = 0x80;
				}
			}
			short match_length = (short)return_value;
			match_length += LZSS_BREAK_EVEN;

			for (short i = 0; i <= match_length; i++) {
				unsigned char cc = window[LZSS_MOD_WINDOW(match_position + i)];
				*output_data++ = cc;
				window[current_position] = cc;
				current_position = LZSS_MOD_WINDOW(current_position + 1);
			}
		}
	}
}
