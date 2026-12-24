// SPDX-License-Identifier: MIT

#ifndef __PRINTFFORMAT_H__
#define __PRINTFFORMAT_H__

#include <stddef.h>

/*
================
Printf_StripShortStrings

Copies a printf format, turning "%hs" and "%hc" into "%s" and "%c". The C library of a
wasi build (musl) refuses the 'h' and prints nothing at all; its "%s" is a char string in
the wide functions too, so the meaning is the same. Everything else is copied as it is.
Returns the format to use: fmt itself if there is nothing to change or it does not fit.
================
*/
template< typename charType >
const charType* Printf_StripShortStrings( const charType* fmt, charType* buffer, size_t size ) {
	size_t length = 0;
	bool changed = false;
	for ( const charType* c = fmt; *c != 0; ) {
		const charType* start = c++;
		if ( *start == '%' ) {
			// flags, width and precision
			while ( *c == '-' || *c == '+' || *c == ' ' || *c == '#' || *c == '.' || *c == '*' || ( *c >= '0' && *c <= '9' ) ) {
				c++;
			}
			const bool strip = *c == 'h' && ( c[ 1 ] == 's' || c[ 1 ] == 'c' );
			for ( const charType* copy = start; copy != c; copy++ ) {
				if ( length + 1 >= size ) {
					return fmt;
				}
				buffer[ length++ ] = *copy;
			}
			if ( strip ) {
				changed = true;
				c++;
			}
			if ( *c == 0 ) {
				break;
			}
			start = c++;	// the conversion, or '%' of "%%"
		}
		if ( length + 1 >= size ) {
			return fmt;
		}
		buffer[ length++ ] = *start;
	}
	buffer[ length ] = 0;
	return changed ? buffer : fmt;
}

#endif /* !__PRINTFFORMAT_H__ */
