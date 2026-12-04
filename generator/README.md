<!--
SPDX-License-Identifier: MIT
SPDX-FileCopyrightText: 2026 SEN Labs e.U.
-->
# ONI generator

The ontologies of SEN are described as [LinkML](https://linkml.io) schemas in `../schema/`. `oni_gen.py` generates from them

- the Haiku resource definitions in `../ontologies/<ontology>/` (the `.rdef` files that `scripts/oni.sh` compiles and installs, and an `ontology.rdef` with the metadata of the ontology from its schema),
- a C++ header per ontology in `../include/` (`SenOnto<Name>.h`) with the names of the attributes and MIME types, so that no code needs string literals of them.

```sh
./generate.sh           # writes the files (needs Python 3 with linkml-runtime)
./generate.sh --check   # writes nothing and fails if a committed file is out of date (CI)
python3 -m unittest discover -s tests -v
```

Do not edit the generated files; change the schema and generate again. The vector icons are hex files in `../schema/icons/`.

## What the schema says

A **class** is a MIME type, a **slot** is a file attribute. Standard LinkML elements are used where they exist (`title`, `description`,
`is_a`, `range`, `slot_uri`); what is specific to Haiku and SEN is in `annotations`.

| Where | Annotation | Meaning |
|-------|-----------|---------|
| schema | `oni_author`, `oni_stable`, `oni_schema_url` | the metadata of the ontology (`ontology.rdef`; the `version` and `description` of the schema are used, too) |
| class | `mime` | the MIME type, required: a supertype (`entity`) or `supertype/name` |
| class | `type_id`, `conforms_to`, `formats` | a **semantic type** instead of a MIME type (`mime` and `type_id` exclude each other): the identifier of the registry (`org.sen-labs.paper`, lower case words separated by dots), the identifiers that it conforms to (comma separated; those of other systems, `public.document`, are allowed) and the MIME types of the files that it can be found on. It becomes `ontologies/<name>/types/<id>.rdef`, an entry of the registry that the package brings in `data/sen/ontologies/<name>/types` (see `sento/docs/semantic-types.md`); there is no MIME type |
| class | `supertype: true` | the class is a supertype (the resource gets the meta MIME type) |
| class (entity) | slot `plural` | the plural of the name of the type (`People`, `Books`), required for every entity type: the slot is on the root class `Entity` of `sen-core` (annotation `type_property`: a property of the type, not an attribute of its files), and each type sets it with `slot_usage: {plural: {ifabsent: "string(People)"}}`. It is written as the resource `SEN:PLURAL`. The SEN server names the folder of the type in the Library of a context after it (`~/Library/People`), and lists of the things of the type use it; it is the text to translate. |
| slot | `type_property` | the slot is a property of the type, not a file attribute: it gets no attribute info and no constant |
| class | `app`, `extensions`, `icon`, `folder_icon` | preferred application (a signature; never set for file types of other programs), file extensions (comma separated: one entry for each), the vector icon (`schema/icons/<name>.hex`), the icon of the relation folder |
| class (relation) | `bidir`, `dynamic`, `contained`, `label`, `inverse_label` | the flavor of the relation (`SEN:bidir`, `SEN:dynamic`, `SEN:self`) and the labels of both directions, written to `SEN:REL:CONFIG` |
| class (relation) | `inverse_only` | `true`: the relation is offered from the side of its target only (`SEN:inverseOnly`): the relations of a file that say its forward direction (the label, "contains") are not listed with its relations, the opposite one ("contained in") is. For a relation whose forward direction is what the self relation of the file shows (Open contained: Composition). |
| class (relation) | `materialise_as` | an entity type (`entity/...`): what an item of this relation stands for. The items of a contained relation (the events of a calendar) are places in the file of the source, not files of their own; when one is kept (Add to Library) or its relations are asked for, the plugin of the relation makes the entity of this type for it (found again by its identifier, so nothing is made twice) and the item is the entity from then on. Without it the relation file is what is kept (a deep link, like the references of a PDF). Written as `SEN:materialiseAs`. |
| class (relation) | `group` | the name of a group of relations (`SEN:group`): the menus of relations show the relations of a group in a submenu of that name |
| class (relation) | `source_attributes` | comma separated attribute names (`SEN:sourceAttributes`): a relation that is worked out when it is asked for (`dynamic`) is offered at every file that has one of them, whatever its type (the temporal relations at any file with a `schema:startDate`); an alternative to `source_types` |
| class (relation) | `source_types`, `exclude_types`, `target_types`, `exclude_target_types` | comma separated MIME types, or the start of one (a supertype such as `audio`), of the files that the relation can start at (without: any file) and cannot start at (this wins): `SEN:sourceTypes`, `SEN:excludeSourceTypes`; and of the files that it can end at (without: the files that it can start at if it is stored at both ends, else any) and cannot end at: `SEN:targetTypes`, `SEN:excludeTargetTypes`. The server offers a relation only for files that fit, and the templates of *New related...* only for the types that fit the target. |
| slot | `attribute` | the name of the file attribute, `<prefix>:<name>`, required (an established vocabulary first, see the developer guide) |
| slot | `bfs_type` | overrides the type of the `range` (`CSTR`, `LONG`, `SHRT`, `LLNG`, `BOOL`, `TIME`, `FLOT`, `DBLE`, `RREF`) |
| slot | `viewable`, `editable`, `searchable`, `width`, `alignment`, `display_as` | the attribute info that Tracker shows; `searchable` (written to the attribute info as `SEN:searchable`, the namespace `attr:` is Haiku's) creates an index on every mounted volume |

The `title` of a slot is its public name (the column title), the `title` of a class its short description. The `description` of a slot goes into the attribute info as `SEN:description` (empty if there is none): programs show it as the help of the field (the tooltips of Shoji), so it is written for the user, in one or two sentences; what only a developer needs goes into a comment of the schema.

The mappings of a schema to other vocabularies and systems are in the SSSOM file next to it (`<schema>.sssom.tsv`: the columns `subject_id`, `predicate_id`, `object_id`, `mapping_justification`, `confidence`; `subject_id` is the identifier of a type); they become the resource `SEN:TYPE:MAPPINGS` of the entry of the type.

## What the generator checks

It refuses a schema in which a class has no MIME type or two classes have the same one, a slot has no valid attribute name or no
title, an attribute is defined twice with a different type or index flag (one name must have one type), an attribute that BFS cannot
index is marked searchable, an icon file is missing, or an entity has relation flavors. The arrays of the attribute info are written
completely and aligned, because the installer reads them by position.

The tests also compare the ontologies with `sento` (the constants of the API must name attributes that exist) and `sensei` (the
attribute mappings and types that plugins declare must exist), when those repositories are next to this one.
