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
/** Title of the journal entry. */
inline constexpr char kTitle[] = "dc:title";
/** Date the entry is about (past, present, or future). */
inline constexpr char kDate[] = "dc:date";
/** Purpose of the entry: reflection, log, plan, or spark. */
inline constexpr char kEntryKind[] = "SEN:entryKind";
/** Comma-separated tags; each can become a Label for the entry. */
inline constexpr char kSubject[] = "dc:subject";
/** Template used to create this entry. */
inline constexpr char kTemplateUsed[] = "prov:used";
}	// namespace attr

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** How a journal entry frames its day. */
inline constexpr Value kEntryKind[] = {
	{"log", ""},
	{"reflection", ""},
	{"plan", ""},
	{"spark", ""},
};
inline constexpr unsigned kEntryKindCount = sizeof(kEntryKind) / sizeof(kEntryKind[0]);
}	// namespace values

namespace mime {
/** Journal Entry: A dated Markdown note for reflecting, logging, planning, or capturing ideas. */
inline constexpr char kJournalEntry[] = "entity/x-vnd.sen-labs.entity.journal-entry";
}	// namespace mime

}	// namespace journal
}	// namespace onto
}	// namespace sen
