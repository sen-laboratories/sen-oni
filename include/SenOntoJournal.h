/*
 * Generated from schema/sen-journal.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoJournal.h
 * @brief Attribute names and MIME types of the ontology "SEN Journal": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace journal {

namespace attr {
/** The title of the entry. */
inline constexpr char kTitle[] = "dc:title";
/** The day that the entry is about, which may be in the past or the future. */
inline constexpr char kDate[] = "dc:date";
/** Whether the entry looks back, logs the day, plans or keeps a spark. */
inline constexpr char kEntryKind[] = "SEN:entryKind";
/** Tags, separated by commas; each becomes a label of the entry. */
inline constexpr char kSubject[] = "dc:subject";
/** The template that the entry was made from. */
inline constexpr char kTemplateUsed[] = "prov:used";
}	// namespace attr

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** How a journal entry looks at its day. */
inline constexpr Value kEntryKind[] = {
	{"log", ""},
	{"reflection", ""},
	{"plan", ""},
	{"spark", ""},
};
inline constexpr unsigned kEntryKindCount = sizeof(kEntryKind) / sizeof(kEntryKind[0]);
}	// namespace values

namespace mime {
/** Journal Entry: a dated note, for looking back, logging the day or planning */
inline constexpr char kJournalEntry[] = "entity/x-vnd.sen-labs.entity.journal-entry";
}	// namespace mime

}	// namespace journal
}	// namespace onto
}	// namespace sen
