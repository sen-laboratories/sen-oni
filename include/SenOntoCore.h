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
/** Unique identifier of the object, a TSID. */
inline constexpr char kSenId[] = "SEN:ID";
/** IDs of the targets of the normal relations of the object (chunked, see SEN:TO:<n>). */
inline constexpr char kSenTo[] = "SEN:TO";
/** IDs of the targets of the meta relations (classification and context) of the object. */
inline constexpr char kSenMeta[] = "SEN:META";
/** The semantic type of the file (document/scientific-paper), set by identify plugins. */
inline constexpr char kSemanticType[] = "META:TYPE";
/** The entity is fictional. */
inline constexpr char kFictional[] = "SEN:fictional";
/** Who may get at the thing and what may be done with it (public, restricted, private); without it the thing is public. */
inline constexpr char kAccessRights[] = "dcterms:accessRights";
/** New objects are put into this classification automatically (sticky). */
inline constexpr char kSticky[] = "SEN:sticky";
/** ID of the source of the relation. */
inline constexpr char kRelSource[] = "SEN:REL:ID";
/** ID of the target of the relation. */
inline constexpr char kRelTarget[] = "SEN:REL:TO";
/** entry_ref of the source, for sources without a SEN:ID. */
inline constexpr char kRelSourceRef[] = "SEN:REL:SRC";
/** entry_ref of the target. */
inline constexpr char kRelTargetRef[] = "SEN:REL:TRG";
/** Identifies one of several relations of the same type between two files. */
inline constexpr char kRelId[] = "SEN:REL:relationId";
/** The target of the relation does not exist (any more). */
inline constexpr char kRelMissing[] = "SEN:REL:missing";
/** The type of the relation where it differs from the one of its folder. */
inline constexpr char kRelType[] = "SEN:relationType";
/** The relation cannot be changed or removed by users. */
inline constexpr char kRelReadonly[] = "SEN:REL:readonly";
/** Label of the relation. */
inline constexpr char kRelLabel[] = "SEN:REL:Label";
/** What kind of relation it is, in a word or two. */
inline constexpr char kRelKind[] = "SEN:REL:Kind";
/** What the text is - an abstract, a summary, a synopsis, a table of contents or a README. */
inline constexpr char kRelDescriptionKind[] = "SEN:REL:Kind";
/** The language of the text, as a language tag (en, de). */
inline constexpr char kRelLanguage[] = "dc:language";
/** A note about the relation, in your own words. */
inline constexpr char kRelDesc[] = "SEN:REL:Desc";
/** The role in the relation, such as editor or professor. */
inline constexpr char kRelRole[] = "SEN:REL:Role";
/** How sure the maker of the relation is that it is right, from 0 to 1. */
inline constexpr char kRelConfidence[] = "SEN:REL:Confidence";
/** The program that made the relation (its signature). */
inline constexpr char kRelProvenance[] = "pav:importedBy";
/** The web address of the source that the relation was taken from. */
inline constexpr char kRelOrigin[] = "pav:importedFrom";
/** When the program that made the relation wrote it last. */
inline constexpr char kRelRefreshed[] = "pav:lastRefreshedOn";
/** The character that an actor plays (a Contribution with the role Actor). */
inline constexpr char kRelCharacter[] = "schema:characterName";
/** The place among the others with the same role (the billing order of the cast), counted from 1. */
inline constexpr char kRelPosition[] = "schema:position";
/** The name of the attribute (dc:title). */
inline constexpr char kAttrName[] = "SEN:attr:name";
/** Type of the value of the attribute (string, int32, bool, time, ...). */
inline constexpr char kAttrType[] = "SEN:attr:type";
/** The attribute is displayed by default, e.g. as a column in views. */
inline constexpr char kAttrViewable[] = "SEN:attr:viewable";
/** The value of the attribute can be edited in views. */
inline constexpr char kAttrEditable[] = "SEN:attr:editable";
/** The attribute is indexed on every volume, so it can be queried. */
inline constexpr char kAttrSearchable[] = "SEN:attr:searchable";
/** Default width of the column of the attribute. */
inline constexpr char kAttrWidth[] = "SEN:attr:width";
/** First page of the place (the number of the physical page; roman page numbers are mapped). */
inline constexpr char kPageStart[] = "schema:pageStart";
/** Last page of the place. */
inline constexpr char kPageEnd[] = "schema:pageEnd";
/** The section of the document, such as 3.2. */
inline constexpr char kSection[] = "SEN:REL:section";
/** The paragraph of the document. */
inline constexpr char kParagraph[] = "SEN:REL:paragraph";
/** The named place in the document (an anchor or link target). */
inline constexpr char kAnchor[] = "SEN:REL:anchor";
/** The heading of the place in the document. */
inline constexpr char kHeading[] = "SEN:REL:heading";
/** Offset of the first character of the selection (oa:TextPositionSelector). */
inline constexpr char kTextStart[] = "oa:start";
/** Offset after the last character of the selection. */
inline constexpr char kTextEnd[] = "oa:end";
/** The first line of the place in the text. */
inline constexpr char kLineStart[] = "SEN:REL:lineStart";
/** The last line of the place in the text. */
inline constexpr char kLineEnd[] = "SEN:REL:lineEnd";
/** Line of the place (the attribute that Haiku's editors understand). */
inline constexpr char kLine[] = "be:line";
/** The column in the line. */
inline constexpr char kColumn[] = "be:column";
/** The version of the plugin (that of its application resource). */
inline constexpr char kPluginVersion[] = "SEN:plugin:version";
/** What the plugin does (extract, enrich, identify, navigate, search). */
inline constexpr char kPluginFeatures[] = "SEN:plugin:features";
/** Whether the plugin extracts relations from files. */
inline constexpr char kPluginExtract[] = "SEN:plugin:extract";
/** Whether the plugin adds data to files. */
inline constexpr char kPluginEnrich[] = "SEN:plugin:enrich";
/** Whether the plugin tells what a file is. */
inline constexpr char kPluginIdentify[] = "SEN:plugin:identify";
/** Whether the plugin finds and opens related places. */
inline constexpr char kPluginNavigate[] = "SEN:plugin:navigate";
/** Whether the plugin searches. */
inline constexpr char kPluginSearch[] = "SEN:plugin:search";
/** Whether the plugin has settings for the settings window. */
inline constexpr char kPluginHasSettings[] = "SEN:plugin:hasSettings";
/** Where the schema of the ontology is published. */
inline constexpr char kOntoSchemaUrl[] = "SEN:onto:schema_url";
/** Who wrote the ontology. */
inline constexpr char kOntoAuthor[] = "SEN:onto:author";
/** The version of the ontology. */
inline constexpr char kOntoVersion[] = "SEN:onto:version";
/** What the ontology describes. */
inline constexpr char kOntoDescription[] = "SEN:onto:description";
/** Whether the ontology is considered stable. */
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
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** The kinds of a composition that are read their own way (the property Kind of the relation Composition). A kind that is not here (a heading, an event) is only what the part is: the relation reads contains and contained in. */
inline constexpr Value kCompositionKind[] = {
	{"lists", ""},
};
inline constexpr unsigned kCompositionKindCount = sizeof(kCompositionKind) / sizeof(kCompositionKind[0]);
/** Who may get at a thing and what may be done with it, as terms of the access rights vocabulary of the EU (the property dcterms:accessRights). It is a privacy setting, not security: Haiku is a single user system, so the level only affects what views show and what is exported. Online lookups, suggestions and links do not act on it yet. */
inline constexpr Value kAccessRight[] = {
	{"Public", ""},
	{"Restricted", ""},
	{"Private", ""},
};
inline constexpr unsigned kAccessRightCount = sizeof(kAccessRight) / sizeof(kAccessRight[0]);
/** What a text is of what it describes (the property Kind of the relation Description). */
inline constexpr Value kDescriptionKind[] = {
	{"abstract", ""},
	{"summary", ""},
	{"table of contents", ""},
	{"synopsis", ""},
	{"readme", ""},
};
inline constexpr unsigned kDescriptionKindCount = sizeof(kDescriptionKind) / sizeof(kDescriptionKind[0]);
/** The kinds of a dependency (the property Kind of the relation). They are those of the relations between Haiku packages (.PackageInfo: provides, requires, supplements, conflicts, freshens, replaces), and uses, which they do not have. */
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
/** Abstract Entity: A semantic entity representing anything. */
inline constexpr char kEntity[] = "entity";
/** Classification: Used for labelling and grouping entities in SEN. */
inline constexpr char kClassification[] = "classification";
/** SEN Relation: a semantic relationship between files and entities in SEN. */
inline constexpr char kRelation[] = "relation";
/** SEN Meta: Describes what other types consist of, e.g. the attributes of a MIME type. */
inline constexpr char kMeta[] = "meta";
/** Object: a general object or Thing in SEN */
inline constexpr char kObject[] = "entity/x-vnd.sen-labs.entity.object";
/** Document Outline: a structural component in a document, e.g. bookmark or label. */
inline constexpr char kDocumentOutlineItem[] = "entity/x-vnd.sen-labs.entity.document.outline-item";
/** Attribute: an attribute of a MIME type (its attribute info), contained in the type. */
inline constexpr char kMimeAttribute[] = "meta/x-vnd.sen-labs.meta-mime-attribute";
/** Label: a more generic label or tag used for simple classification */
inline constexpr char kLabel[] = "classification/x-vnd.sen-labs.entity.label";
/** Topic: a subject or theme associated with an entity */
inline constexpr char kTopic[] = "classification/x-vnd.sen-labs.entity.topic";
/** Concept: an abstract idea */
inline constexpr char kConcept[] = "classification/x-vnd.sen-labs.entity.concept";
/** Collection: a group of entities */
inline constexpr char kCollection[] = "classification/x-vnd.sen-labs.entity.collection";
/** Context: top-level container for grouping things */
inline constexpr char kContext[] = "classification/x-vnd.sen-labs.entity.context";
/** Association: special relation used for classification. */
inline constexpr char kAssociation[] = "relation/x-vnd.sen-labs.relation.association";
/** Contribution: what a person or an organization did for a work (a movie, a book, a piece of music): the role says what (Director, Writer, Producer, Actor, Cinematographer, Composer, Editor, Staff, ...), the character the part of an actor, the position the place in the credits. */
inline constexpr char kContribution[] = "relation/x-vnd.sen-labs.relation.contribution";
/** Generic Reference: generic reference to another entity. */
inline constexpr char kReference[] = "relation/x-vnd.sen-labs.relation.reference";
/** Description: a text (an abstract, a summary, a synopsis, a README) describes a thing; the kind says what the text is of it, the language that of the text. */
inline constexpr char kDescription[] = "relation/x-vnd.sen-labs.relation.description";
/** Composition: relates a whole to its parts (a document and its sections, a calendar and its events). The relation has a nominal name; what a particular relation says is its label (contains, contained in). */
inline constexpr char kContains[] = "relation/x-vnd.sen-labs.relation.contains";
/** Document Reference: structural reference to a document outline element. */
inline constexpr char kDocumentReference[] = "relation/x-vnd.sen-labs.relation.docref";
/** Dependency: a dependency between two things, like those between Haiku packages. The property Kind says what it is: provides, requires, uses, supplements, conflicts, freshens or replaces (see DependencyKind). The label is the one of the kind ("provides"), and the opposite direction says it the other way ("provided by"). */
inline constexpr char kDependency[] = "relation/x-vnd.sen-labs.relation.dependency";
/** Textual Reference: reference to a plaintext document. */
inline constexpr char kTextReference[] = "relation/x-vnd.sen-labs.relation.textref";
/** SEN Plugin: a SEN plugin for handling various semantic tasks on entities or relations. */
inline constexpr char kPlugin[] = "application/x-vnd.sen-labs.plugin";
/** Ontology: defines a set of file types for Entities and Relations in SEN. */
inline constexpr char kOntology[] = "application/x-vnd.sen-labs.ontology";
}	// namespace mime

}	// namespace core
}	// namespace onto
}	// namespace sen
