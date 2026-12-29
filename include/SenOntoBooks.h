/*
 * Generated from schema/sen-books.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoBooks.h
 * @brief Attribute names and MIME types of the ontology "SEN Books": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace books {

namespace attr {
/** Title of the book. */
inline constexpr char kTitle[] = "dc:title";
/** Authors of the book. */
inline constexpr char kCreator[] = "dc:creator";
/** Topics or keywords describing what the book is about. */
inline constexpr char kSubject[] = "dc:subject";
/** Languages of the text, as language codes (e.g., en, de). */
inline constexpr char kLanguage[] = "dc:language";
/** Publisher of this edition. */
inline constexpr char kPublisher[] = "dc:publisher";
/** Publication date of this edition. */
inline constexpr char kDate[] = "dc:date";
/** Library classification code (Dewey, LoC, etc.). */
inline constexpr char kBookClass[] = "SEN:classification";
/** Book format (hardcover, paperback, e-book). */
inline constexpr char kBookFormat[] = "schema:bookFormat";
/** ISBN of this edition. */
inline constexpr char kIsbn[] = "schema:isbn";
/** Total number of pages. */
inline constexpr char kNumberOfPages[] = "schema:numberOfPages";
/** Links to this book on external sites (OpenLibrary, Wikidata). */
inline constexpr char kSameAs[] = "schema:sameAs";
/** Opening words of the quote. */
inline constexpr char kQuoteStart[] = "SEN:REL:textStart";
/** Closing words of the quote. */
inline constexpr char kQuoteEnd[] = "SEN:REL:textEnd";
/** Where in the book the quote comes from. */
inline constexpr char kQuoteSource[] = "dc:source";
}	// namespace attr

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmultichar"

/** An attribute that is queried and needs a BFS index on every volume (the type of the index is that of the attribute, a time is indexed as the integer that holds it: sen::IndexTypeOf() of SenAttributes.h). */
struct Index {
	const char* name;
	uint32_t    type;
};
/** The indices of this ontology: created by the ontology installer and by the SEN server on every mounted volume. */
inline constexpr Index kIndices[] = {
	{attr::kIsbn, 'CSTR'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace mime {
/** Book: A book entity. */
inline constexpr char kBook[] = "entity/x-vnd.sen-labs.entity.book";
/** Authorship: Authorship of a work. */
inline constexpr char kAuthorship[] = "relation/x-vnd.sen-labs.relation.authorship";
/** Book Quote: A quote referencing a passage in a book. */
inline constexpr char kBookQuote[] = "relation/x-vnd.sen-labs.relation.book.quote";
}	// namespace mime

}	// namespace books
}	// namespace onto
}	// namespace sen
