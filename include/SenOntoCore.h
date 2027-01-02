/*
 * Generated from schema/sen-core.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoCore.h
 * @brief Attribute names and MIME types of the ontology "SEN Core": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace core {

namespace attr {
/** Unique identifier for this object (TSID). */
inline constexpr char kSenId[] = "SEN:ID";
/** Target IDs of this object's regular relations (chunked across SEN:TO:<n>). */
inline constexpr char kSenTo[] = "SEN:TO";
/** Target IDs of this object's meta relations (classifications and contexts). */
inline constexpr char kSenMeta[] = "SEN:META";
/** Semantic file type (e.g., document/scientific-paper), set by identify plugins. */
inline constexpr char kSemanticType[] = "META:TYPE";
/** Marks this entity as fictional. */
inline constexpr char kFictional[] = "SEN:fictional";
/** Privacy level for views and exports (public, restricted, private). Defaults to public. */
inline constexpr char kAccessRights[] = "dcterms:accessRights";
/** When enabled, new objects are automatically added to this classification. */
inline constexpr char kSticky[] = "SEN:sticky";
/** What the context is for. */
inline constexpr char kContextDescription[] = "dc:description";
/** From when the context is active. */
inline constexpr char kActiveFrom[] = "schema:startDate";
/** Until when the context is active. */
inline constexpr char kActiveUntil[] = "schema:endDate";
/** Start as a day or an approximate date (EDTF). */
inline constexpr char kActiveFromEdtf[] = "SEN:startDateEdtf";
/** End as a day or an approximate date (EDTF). */
inline constexpr char kActiveUntilEdtf[] = "SEN:endDateEdtf";
/** Switch to the context when this computer is near a place that the context is located near. */
inline constexpr char kActivateNearby[] = "SEN:activateNearby";
/** Switch to the context at its start, or while an event takes place that it is active during. */
inline constexpr char kActivateOnTime[] = "SEN:activateOnTime";
/** ID of the relation's source object. */
inline constexpr char kRelSource[] = "SEN:REL:ID";
/** ID of the relation's target object. */
inline constexpr char kRelTarget[] = "SEN:REL:TO";
/** Filesystem reference (entry_ref) of the source, for files without a SEN:ID. */
inline constexpr char kRelSourceRef[] = "SEN:REL:SRC";
/** Filesystem reference (entry_ref) of the target. */
inline constexpr char kRelTargetRef[] = "SEN:REL:TRG";
/** Distinguishes multiple relations of the same type between two files. */
inline constexpr char kRelId[] = "SEN:REL:relationId";
/** Indicates that the relation's target file no longer exists. */
inline constexpr char kRelMissing[] = "SEN:REL:missing";
/** Specific relation type when it differs from its folder's type. */
inline constexpr char kRelType[] = "SEN:relationType";
/** Prevents users from editing or deleting this relation. */
inline constexpr char kRelReadonly[] = "SEN:REL:readonly";
/** Display label for the relation. */
inline constexpr char kRelLabel[] = "SEN:REL:Label";
/** Short word or phrase specifying the kind of relation. */
inline constexpr char kRelKind[] = "SEN:REL:Kind";
/** Kind of descriptive text (abstract, summary, synopsis, table of contents, or README). */
inline constexpr char kRelDescriptionKind[] = "SEN:REL:Kind";
/** Language of the text, as a language tag (e.g., en, de). */
inline constexpr char kRelLanguage[] = "dc:language";
/** Personal note about this relation. */
inline constexpr char kRelDesc[] = "SEN:REL:Desc";
/** Role in the relation (e.g., editor, professor). */
inline constexpr char kRelRole[] = "SEN:REL:Role";
/** Creator's confidence score for this relation, from 0 to 1. */
inline constexpr char kRelConfidence[] = "SEN:REL:Confidence";
/** Signature of the app or plugin that created this relation. */
inline constexpr char kRelProvenance[] = "pav:importedBy";
/** Source URL from which this relation was obtained. */
inline constexpr char kRelOrigin[] = "pav:importedFrom";
/** When the app or plugin last updated this relation. */
inline constexpr char kRelRefreshed[] = "pav:lastRefreshedOn";
/** Character played by an actor (for a Contribution with role Actor). */
inline constexpr char kRelCharacter[] = "schema:characterName";
/** Order among contributors with the same role (e.g., cast billing order, starting at 1). */
inline constexpr char kRelPosition[] = "schema:position";
/** Internal attribute name (e.g., dc:title). */
inline constexpr char kAttrName[] = "SEN:attr:name";
/** Data type of the attribute value (string, int32, bool, time, etc.). */
inline constexpr char kAttrType[] = "SEN:attr:type";
/** Show this attribute by default (for example, as a column in Akita). */
inline constexpr char kAttrViewable[] = "SEN:attr:viewable";
/** Allow editing this attribute's value directly in views. */
inline constexpr char kAttrEditable[] = "SEN:attr:editable";
/** Index this attribute across volumes so it can be queried. */
inline constexpr char kAttrSearchable[] = "SEN:attr:searchable";
/** Default column width for this attribute. */
inline constexpr char kAttrWidth[] = "SEN:attr:width";
/** Starting page number (physical page; Roman numerals are mapped). */
inline constexpr char kPageStart[] = "schema:pageStart";
/** Ending page number. */
inline constexpr char kPageEnd[] = "schema:pageEnd";
/** Document section identifier (e.g., 3.2). */
inline constexpr char kSection[] = "SEN:REL:section";
/** Paragraph within the document. */
inline constexpr char kParagraph[] = "SEN:REL:paragraph";
/** Named anchor or link target within the document. */
inline constexpr char kAnchor[] = "SEN:REL:anchor";
/** Heading of the referenced section. */
inline constexpr char kHeading[] = "SEN:REL:heading";
/** Character offset where the selection starts (oa:TextPositionSelector). */
inline constexpr char kTextStart[] = "oa:start";
/** Character offset immediately after the selection ends. */
inline constexpr char kTextEnd[] = "oa:end";
/** Starting line number in the text. */
inline constexpr char kLineStart[] = "SEN:REL:lineStart";
/** Ending line number in the text. */
inline constexpr char kLineEnd[] = "SEN:REL:lineEnd";
/** Line number in the file (recognized by Haiku editors). */
inline constexpr char kLine[] = "be:line";
/** Column number on the line. */
inline constexpr char kColumn[] = "be:column";
/** Plugin version (from its application resources). */
inline constexpr char kPluginVersion[] = "SEN:plugin:version";
/** Capabilities supported by this plugin (extract, enrich, identify, navigate, search). */
inline constexpr char kPluginFeatures[] = "SEN:plugin:features";
/** Whether this plugin extracts relations from files. */
inline constexpr char kPluginExtract[] = "SEN:plugin:extract";
/** Whether this plugin enriches files with metadata. */
inline constexpr char kPluginEnrich[] = "SEN:plugin:enrich";
/** Whether this plugin identifies semantic file types. */
inline constexpr char kPluginIdentify[] = "SEN:plugin:identify";
/** Whether this plugin resolves and opens related targets. */
inline constexpr char kPluginNavigate[] = "SEN:plugin:navigate";
/** Whether this plugin supports search. */
inline constexpr char kPluginSearch[] = "SEN:plugin:search";
/** Whether this plugin provides a settings panel in SEN Settings. */
inline constexpr char kPluginHasSettings[] = "SEN:plugin:hasSettings";
/** URL where this ontology's schema is published. */
inline constexpr char kOntoSchemaUrl[] = "SEN:onto:schema_url";
/** Author of the ontology. */
inline constexpr char kOntoAuthor[] = "SEN:onto:author";
/** Version of the ontology. */
inline constexpr char kOntoVersion[] = "SEN:onto:version";
/** Summary of what this ontology covers. */
inline constexpr char kOntoDescription[] = "SEN:onto:description";
/** Whether this ontology is considered stable. */
inline constexpr char kOntoStable[] = "SEN:onto:stable";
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
	{attr::kSenId, 'CSTR'},
	{attr::kSenTo, 'CSTR'},
	{"SEN:TO:1", 'CSTR'},
	{"SEN:TO:2", 'CSTR'},
	{"SEN:TO:3", 'CSTR'},
	{"SEN:TO:4", 'CSTR'},
	{"SEN:TO:5", 'CSTR'},
	{"SEN:TO:6", 'CSTR'},
	{"SEN:TO:7", 'CSTR'},
	{attr::kSenMeta, 'CSTR'},
	{"SEN:META:1", 'CSTR'},
	{"SEN:META:2", 'CSTR'},
	{"SEN:META:3", 'CSTR'},
	{"SEN:META:4", 'CSTR'},
	{"SEN:META:5", 'CSTR'},
	{"SEN:META:6", 'CSTR'},
	{"SEN:META:7", 'CSTR'},
	{attr::kSemanticType, 'CSTR'},
	{attr::kActiveFrom, 'TIME'},
	{attr::kActiveUntil, 'TIME'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** Special kinds of Composition relations with their own phrasing. Other parts (like headings or events) simply read as "contains" and "contained in". */
inline constexpr Value kCompositionKind[] = {
	{"lists", ""},
};
inline constexpr unsigned kCompositionKindCount = sizeof(kCompositionKind) / sizeof(kCompositionKind[0]);
/** Controls visibility and exportability using EU access-rights terms (dcterms:accessRights). Because Haiku is a single-user system, this is a privacy preference rather than access security. It controls what views show, what exports contain, and whether something may be looked up online. */
inline constexpr Value kAccessRight[] = {
	{"Public", ""},
	{"Restricted", ""},
	{"Private", ""},
};
inline constexpr unsigned kAccessRightCount = sizeof(kAccessRight) / sizeof(kAccessRight[0]);
/** What kind of descriptive text this is (the Kind property of a Description relation). */
inline constexpr Value kDescriptionKind[] = {
	{"abstract", ""},
	{"summary", ""},
	{"table of contents", ""},
	{"synopsis", ""},
	{"readme", ""},
};
inline constexpr unsigned kDescriptionKindCount = sizeof(kDescriptionKind) / sizeof(kDescriptionKind[0]);
/** Kinds of Dependency relations, matching Haiku package relations (.PackageInfo: provides, requires, supplements, conflicts, freshens, replaces) plus "uses". */
inline constexpr Value kDependencyKind[] = {
	{"provides", ""},
	{"requires", ""},
	{"uses", ""},
	{"supplements", ""},
	{"conflicts", ""},
	{"freshens", ""},
	{"replaces", ""},
};
inline constexpr unsigned kDependencyKindCount = sizeof(kDependencyKind) / sizeof(kDependencyKind[0]);
}	// namespace values

namespace mime {
/** Abstract Entity: Base semantic entity representing anything. */
inline constexpr char kEntity[] = "entity";
/** Classification: Used to label, group, and organize entities in SEN. */
inline constexpr char kClassification[] = "classification";
/** SEN Relation: A semantic relationship between files or entities in SEN. */
inline constexpr char kRelation[] = "relation";
/** SEN Meta: Metadata describing other types, such as a MIME type's attributes. */
inline constexpr char kMeta[] = "meta";
/** Object: A general object or thing in SEN. */
inline constexpr char kObject[] = "entity/x-vnd.sen-labs.entity.object";
/** Document Outline: A structural element inside a document (such as a heading or bookmark). */
inline constexpr char kDocumentOutlineItem[] = "entity/x-vnd.sen-labs.entity.document.outline-item";
/** Attribute: An attribute definition belonging to a MIME type. */
inline constexpr char kMimeAttribute[] = "meta/x-vnd.sen-labs.meta-mime-attribute";
/** Label: A lightweight label or tag for simple organization. */
inline constexpr char kLabel[] = "classification/x-vnd.sen-labs.entity.label";
/** Topic: A subject or theme associated with an entity. */
inline constexpr char kTopic[] = "classification/x-vnd.sen-labs.entity.topic";
/** Concept: An abstract idea or concept. */
inline constexpr char kConcept[] = "classification/x-vnd.sen-labs.entity.concept";
/** Collection: A curated group of entities. */
inline constexpr char kCollection[] = "classification/x-vnd.sen-labs.entity.collection";
/** Context: Top-level container for grouping related work and items. */
inline constexpr char kContext[] = "classification/x-vnd.sen-labs.entity.context";
/** Association: Special relation linking items to a classification or context. */
inline constexpr char kAssociation[] = "relation/x-vnd.sen-labs.relation.association";
/** Contribution: A person's or organization's contribution to a work (movie, book, music): role (Director, Writer, Actor, etc.), character name, and billing order. */
inline constexpr char kContribution[] = "relation/x-vnd.sen-labs.relation.contribution";
/** Generic Reference: Generic reference to another entity. */
inline constexpr char kReference[] = "relation/x-vnd.sen-labs.relation.reference";
/** Description: Links a descriptive text (abstract, summary, synopsis, README) to the item it describes, with kind and language. */
inline constexpr char kDescription[] = "relation/x-vnd.sen-labs.relation.description";
/** Composition: Links a whole to its parts (such as a document and its sections, or a calendar and its events), reading as "contains" and "contained in". */
inline constexpr char kContains[] = "relation/x-vnd.sen-labs.relation.contains";
/** Document Reference: Structural reference to a location or outline item in a document. */
inline constexpr char kDocumentReference[] = "relation/x-vnd.sen-labs.relation.docref";
/** Dependency: A dependency between two items (modeled after Haiku packages): provides, requires, uses, supplements, conflicts, freshens, or replaces. */
inline constexpr char kDependency[] = "relation/x-vnd.sen-labs.relation.dependency";
/** Textual Reference: Reference to a location or selection in a plain-text file. */
inline constexpr char kTextReference[] = "relation/x-vnd.sen-labs.relation.textref";
/** SEN Plugin: A SEN plugin for semantic extraction, enrichment, identification, navigation, or search. */
inline constexpr char kPlugin[] = "application/x-vnd.sen-labs.plugin";
/** Ontology: Defines a collection of entity, classification, and relation types for SEN. */
inline constexpr char kOntology[] = "application/x-vnd.sen-labs.ontology";
}	// namespace mime

}	// namespace core
}	// namespace onto
}	// namespace sen
