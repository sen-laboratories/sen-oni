#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# SPDX-FileCopyrightText: 2026 SEN Labs e.U.
"""
oni_gen: generates the artifacts of an ONI ontology from its LinkML schema.

    oni_gen.py <schema.yaml>... --rdef-dir ontologies --header-dir include

For every schema it writes
  * the Haiku resource definitions (.rdef) of the MIME types of the classes defined in the schema,
  * ontology.rdef: the description of the ontology (schema URL, version, author, ...), which the installer writes as the
    attributes of the ontology in the SEN configuration (resources become attributes, see resattr),
  * a C++ header with the constants of the attribute names and MIME types (SenOnto<Name>.h).

The vocabulary of annotations that it understands is described in README.md. Generation is deterministic: the same schema
always gives the same files, so that CI can check that the committed files are up to date.
"""
import argparse
import os
import re
import sys
from dataclasses import dataclass, field

from linkml_runtime.utils.schemaview import SchemaView

# LinkML range -> BFS / Haiku type code
RANGE_TYPES = {
    'string': 'CSTR', 'uriorcurie': 'CSTR', 'uri': 'CSTR', 'integer': 'LONG', 'boolean': 'BOOL',
    'datetime': 'TIME', 'date': 'TIME', 'float': 'FLOT', 'double': 'DBLE',
}
BFS_TYPES = {'CSTR', 'LONG', 'SHRT', 'LLNG', 'BOOL', 'TIME', 'FLOT', 'DBLE', 'RREF'}
# BFS can index only these
INDEXABLE = {'CSTR', 'LONG', 'SHRT', 'LLNG', 'TIME', 'FLOT', 'DBLE'}
ATTR_NAME_PATTERN = re.compile(r'^[A-Za-z][A-Za-z0-9_]*(:[A-Za-z0-9_.\-]+)+$')
MAX_ATTR_NAME = 255   # B_ATTR_NAME_LENGTH


class SchemaError(Exception):
    pass


def annotation(obj, key, default=None):
    """The value of an annotation of a LinkML element, or the default."""
    annotations = getattr(obj, 'annotations', None)
    if annotations and key in annotations:
        return annotations[key].value
    return default


def is_type_property(slot):
    """A slot that is a property of the type (annotation type_property: the plural), not an attribute of its files."""
    return bool(annotation(slot, 'type_property', False))


def plural_of(sv, cls_name):
    """The plural of a type: the slot `plural` of the root entity class, set for the type with slot_usage (ifabsent: string(People)); None if the type has none."""
    for slot in sv.class_induced_slots(cls_name):
        if slot.name == 'plural':
            value = (slot.ifabsent or '').strip()
            if value.startswith('string(') and value.endswith(')'):
                return value[len('string('):-1].strip() or None
    return None


@dataclass
class Attribute:
    slot: str
    name: str          # name of the BFS attribute
    public: str
    type: str
    viewable: bool = True
    editable: bool = True
    searchable: bool = False
    is_list: bool = False        # the value is a list in one string (authors, subjects), see sento SenList.h
    list_separator: str = ''     # the ONE character that separates the values of a list, empty for an attribute that is no list
    width: int = 60
    alignment: int = 0
    display_as: str = ''
    description: str = ''
    descriptions: tuple = ()   # what each value of `values` means, in a sentence (the description of the value in the schema); empty if none of them has one
    values: tuple = ()   # the common values of an attribute whose range is an enum of the schema: ((text, meaning, stored), ...), see enum_values()
    allow_multiple: bool = False   # several of the values at once (annotation allow_multiple: true); no attribute uses it yet, the control offers it for later
    allow_custom: bool = True   # other text than the common values is allowed too (annotation allow_custom: false makes the list the only choice)
    chunks: int = 1    # a list that continues in <name>:1, <name>:2, ... (all with the same definition)
    is_chunk: bool = False   # one of those continuation attributes


def humanize(name):
    """WeddingAnniversary -> Wedding anniversary: the text of a value of an enum that has no title"""
    words = re.sub(r'(?<=[a-z0-9])(?=[A-Z])', ' ', name).split(' ')
    return ' '.join([words[0]] + [w.lower() for w in words[1:]])


def enum_values(enum):
    """The values of an enum as ((text, meaning, stored), ...): the text that is shown and stored (the title of the value, else its key with the words apart), what it means (the Wikidata
    item `Q47223` of its `meaning`, else empty) and what is stored in its place (the annotation `value`: the address of the home page of a service, which the attribute asks for, while
    its name is shown; empty: the text is stored)"""
    values = []
    for key, pv in enum.permissible_values.items():
        text = getattr(pv, 'title', None) or humanize(str(key))
        # (only a Wikidata item is a meaning here: the term of another vocabulary, e.g. an access right of the EU, is not one)
        meaning = str(pv.meaning).split(':', 1)[-1] if getattr(pv, 'meaning', None) and str(pv.meaning).startswith('wd:') else ''
        values.append((text, meaning, str(annotation(pv, 'value', '') or '')))
    return tuple(values)


def enum_descriptions(enum):
    """The description of each value of an enum (a short sentence for the help of a choice), in the order of enum_values(); () if no value has one"""
    texts = tuple(one_line(getattr(pv, 'description', None) or '') for pv in enum.permissible_values.values())
    return texts if any(texts) else ()


def camel(name):
    return ''.join(part[:1].upper() + part[1:] for part in re.split(r'[_\W]+', name) if part)


def one_line(text):
    return ' '.join((text or '').split())


def rdef_string(text):
    return '"' + one_line(text).replace('\\', '\\\\').replace('"', '\\"') + '"'


def read_attribute(sv, slot_name):
    slot = sv.get_slot(slot_name)
    if slot is None:
        raise SchemaError(f'unknown slot {slot_name}')
    name = annotation(slot, 'attribute')
    if not name:
        raise SchemaError(f'slot {slot_name} has no "attribute" annotation (name of the file attribute)')
    if not ATTR_NAME_PATTERN.match(name) or len(name) > MAX_ATTR_NAME:
        raise SchemaError(f'slot {slot_name}: "{name}" is not a valid attribute name (<prefix>:<name>)')
    type_code = annotation(slot, 'bfs_type')
    range_name = slot.range or sv.schema.default_range or 'string'
    enum = sv.get_enum(range_name) if range_name not in RANGE_TYPES else None
    if type_code is None:
        if enum is not None:
            type_code = 'CSTR'		# (an enum is text: the attribute holds the text of one of its values, or another text if allow_custom says so)
        elif range_name not in RANGE_TYPES:
            raise SchemaError(f'slot {slot_name}: range {range_name} has no BFS type, set the annotation bfs_type')
        else:
            type_code = RANGE_TYPES[range_name]
    if type_code not in BFS_TYPES:
        raise SchemaError(f'slot {slot_name}: unknown bfs_type {type_code}')
    if not slot.title:
        raise SchemaError(f'slot {slot_name} has no title (the public name of the attribute)')
    searchable = bool(annotation(slot, 'searchable', False))
    if searchable and type_code not in INDEXABLE:
        raise SchemaError(f'slot {slot_name}: a {type_code} attribute cannot be indexed')
    is_list, list_separator = read_list(slot, slot_name, type_code)
    return Attribute(
        slot=slot_name, name=name, public=slot.title, type=type_code,
        viewable=bool(annotation(slot, 'viewable', True)), editable=bool(annotation(slot, 'editable', True)),
        searchable=searchable, is_list=is_list, list_separator=list_separator,
        width=column_width(int(annotation(slot, 'width', 60)), slot.title),
        alignment=int(annotation(slot, 'alignment', 0)), display_as=str(annotation(slot, 'display_as', 'date' if range_name == 'date' else '')),
        description=one_line(slot.description), chunks=int(annotation(slot, 'chunks', 1)),
        values=enum_values(enum) if enum is not None else (), descriptions=enum_descriptions(enum) if enum is not None else (), allow_custom=bool(annotation(slot, 'allow_custom', True)), allow_multiple=bool(annotation(slot, 'allow_multiple', False)))


LIST_SEPARATOR_DEFAULT = ','   # (Haiku's People keeps the groups of a person in META:group like this)
# the fields of the attribute info that are SEN's own and not Haiku's ("attr:" is the namespace of Haiku)
SEN_FIELDS = ('searchable', 'is_list', 'list_separator', 'description')


def read_list(slot, slot_name, type_code):
    """Whether the value of an attribute is a list in one string, and with what character its values are separated. `is_list: true` in the annotations
    of the slot; `list_separator` is the one character (default ','); it is an error without `is_list`. The values can be put in quotes to hold the
    separator itself (SenList.h), so any character is fine except quotes, a backslash and line breaks."""
    is_list = bool(annotation(slot, 'is_list', False))
    separator = annotation(slot, 'list_separator', None)
    if not is_list:
        if separator not in (None, ''):
            raise SchemaError(f'slot {slot_name}: list_separator without is_list')
        return False, ''
    if type_code != 'CSTR':
        raise SchemaError(f'slot {slot_name}: a list is kept in a string attribute, not in a {type_code}')
    separator = LIST_SEPARATOR_DEFAULT if separator in (None, '') else str(separator)
    if len(separator) != 1 or separator in '"\'\\\n\r':
        raise SchemaError(f'slot {slot_name}: list_separator must be one character that is no quote, backslash or line break, not {separator!r}')
    return True, separator


def column_width(width, title):
    """The width of the column of an attribute: as given, but not less than what its title needs (in a plain font about 7 pixels a character and
    some room for the margins), so that the title of a column is never cut."""
    return max(width, len(title) * 7 + 24)


def expand(attribute):
    """The attributes a slot stands for: the attribute itself, and for a list that is chunked (BFS indexes only the first 255
    bytes of a string) the attributes that it continues in: SEN:TO, SEN:TO:1, SEN:TO:2, ..."""
    result = [attribute]
    for index in range(1, attribute.chunks):
        result.append(Attribute(
            slot=f'{attribute.slot}_{index}', name=f'{attribute.name}:{index}', public=f'{attribute.public} ({index + 1})',
            type=attribute.type, viewable=attribute.viewable, editable=attribute.editable, searchable=attribute.searchable,
            is_list=attribute.is_list, list_separator=attribute.list_separator, width=attribute.width, alignment=attribute.alignment, display_as=attribute.display_as,
            description=attribute.description, chunks=1, is_chunk=True))
    return result


def all_attributes(sv):
    """All attributes of the schema and its imports, with the consistency check: one attribute name means one definition."""
    attributes = {}
    for slot_name in sv.all_slots():
        if is_type_property(sv.get_slot(slot_name)):
            continue
        attribute = read_attribute(sv, slot_name)
        known = attributes.get(attribute.name)
        if known is not None and (known.is_list, known.list_separator) != (attribute.is_list, attribute.list_separator):
            raise SchemaError(
                f'attribute {attribute.name} is a list in {known.slot} and not in {slot_name} (or the separators differ): '
                f'one name must have one definition, other programs read it by name')
        if known is not None and (known.type, known.searchable) != (attribute.type, attribute.searchable):
            raise SchemaError(
                f'attribute {attribute.name} is defined twice with different type or index flag '
                f'({known.slot}: {known.type}/{known.searchable}, {slot_name}: {attribute.type}/{attribute.searchable}); '
                f'one name must have one type, and the installer removes the index of an attribute marked as not searchable')
        for each in expand(attribute):
            attributes[each.name] = each
    return attributes


@dataclass
class MimeClass:
    cls_name: str
    mime: str
    supertype: bool
    title: str
    description: str
    app: str = None
    extensions: str = None
    sniffer_rule: str = None   # how Haiku knows a file of the type by what is in it (the extensions alone do not count for a text file: it is sniffed as text/plain)
    icon: str = None
    folder_icon: str = None
    plural: str = None      # the plural of the name of the type (`People`): the folder of the type in the Library of a context (sento SenLibrary.h); the base of translated lists
    attributes: list = field(default_factory=list)
    config: dict = None
    overlay: bool = False   # a type of the system or of another program: only its attribute info is written (the description, the icon... stay as they are)
    relabel: bool = False   # an overlay that also gives the type its own short and long description (a label that tells it from a type of SEN)


def kind_labels(sv, cls_name, enum_name):
    """The kinds of a relation that are read their own way, as ((kind, label of the opposite direction), ...): the values of the enum that have the annotation `inverse_label`."""
    enum = sv.get_enum(enum_name)
    if enum is None:
        raise SchemaError(f'class {cls_name}: kind_labels names an enum of the schema, {enum_name} is none')
    labels = [(pv.title or key, str(annotation(pv, 'inverse_label', ''))) for key, pv in enum.permissible_values.items()]
    labels = tuple((kind, inverse) for kind, inverse in labels if inverse)
    if not labels:
        raise SchemaError(f'class {cls_name}: no value of {enum_name} has the annotation inverse_label')
    return labels


def class_slots(sv, cls, path=()):
    """The slots of a class, then those of its mixins (a mixin is a set of slots that several types share, without being a type: it has no MIME type of its own)."""
    names = list(cls.slots or [])
    for mixin_name in cls.mixins or []:
        mixin = sv.get_class(mixin_name)
        if mixin is None:
            raise SchemaError(f'class {cls.name}: the mixin {mixin_name} is not in the schema')
        if not mixin.mixin:
            raise SchemaError(f'class {cls.name}: {mixin_name} is used as a mixin and has not "mixin: true"')
        if mixin_name in path:
            raise SchemaError(f'class {cls.name}: the mixin {mixin_name} uses itself')
        names += [slot for slot in class_slots(sv, mixin, path + (mixin_name,)) if slot not in names]
    return names


def read_classes(sv, schema_dir):
    classes = []
    seen = {}
    for cls_name, cls in sv.schema.classes.items():
        if cls.mixin:
            continue
        mime = annotation(cls, 'mime')
        if not mime:
            raise SchemaError(f'class {cls_name} has no "mime" annotation (its MIME type)')
        if mime in seen:
            raise SchemaError(f'MIME type {mime} is used by {seen[mime]} and {cls_name}')
        seen[mime] = cls_name
        supertype = bool(annotation(cls, 'supertype', False))
        if supertype == ('/' in mime):
            raise SchemaError(f'class {cls_name}: {mime} looks like a {"sub" if supertype else "super"}type')
        if not cls.title:
            raise SchemaError(f'class {cls_name} has no title (short description of the type)')
        plural = plural_of(sv, cls_name)
        if mime.startswith('entity/') and not plural and not annotation(cls, 'overlay', False):
            raise SchemaError(f'class {cls_name}: an entity type needs its plural: slot_usage of the slot "plural" with ifabsent: string(People) (the slot is on the class Entity of sen-core)')
        mc = MimeClass(cls_name, mime, supertype, one_line(cls.title), one_line(cls.description),
                       app=annotation(cls, 'app'), extensions=annotation(cls, 'extensions'), sniffer_rule=annotation(cls, 'sniffer_rule'),
                       icon=annotation(cls, 'icon'), folder_icon=annotation(cls, 'folder_icon'), plural=plural,
                       overlay=bool(annotation(cls, 'overlay', False)), relabel=bool(annotation(cls, 'relabel', False)))
        for icon in (mc.icon, mc.folder_icon):
            if icon and not os.path.exists(os.path.join(schema_dir, 'icons', icon + '.hex')):
                raise SchemaError(f'class {cls_name}: icon file icons/{icon}.hex does not exist')
        mc.attributes = [each for slot in class_slots(sv, cls) if not is_type_property(sv.get_slot(slot)) for each in expand(read_attribute(sv, slot))]
        flags = {key: annotation(cls, key) for key in ('bidir', 'dynamic', 'contained', 'remote', 'inverse_only', 'lazy', 'label', 'inverse_label', 'inverse_plural', 'materialise_as', 'opens_source', 'folded_by',
                                                         'source_types', 'source_attributes', 'exclude_types', 'target_types', 'exclude_target_types', 'group')}
        kinds = annotation(cls, 'kind_labels')
        flags['kind_labels'] = kind_labels(sv, cls_name, str(kinds)) if kinds else None
        if any(value is not None for value in flags.values()):
            if not (mime.startswith('relation/') or mime == 'relation'):
                raise SchemaError(f'class {cls_name}: relation flavors on a type that is not a relation')
            if flags['materialise_as'] and not str(flags['materialise_as']).startswith('entity/'):
                raise SchemaError(f'class {cls_name}: materialise_as names an entity type (entity/...), not {flags["materialise_as"]}')
            mc.config = flags
        classes.append(mc)
    return classes


def indent_lines(lines, tabs=1):
    return [('\t' * tabs + line) if line else line for line in lines]


def hex_block(schema_dir, icon):
    with open(os.path.join(schema_dir, 'icons', icon + '.hex')) as f:
        return ['\t' + line.strip() for line in f if line.strip()]


def boolean(value):
    return 'true' if value else 'false'


def render_rdef(mc, schema_file, schema_dir):
    out = [f'// Generated from {schema_file} by oni_gen.py: do not edit.',
           '// SPDX-License-Identifier: MIT',
           '// SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.', '']
    n = 0

    def resource(text):
        nonlocal n
        out.append(f'resource({n}, {text}')
        n += 1

    if mc.supertype:
        resource('"BEOS:TYPE") #\'MIMS\' "application/x-vnd.Be-meta-mime";')
    resource(f'"META:TYPE") {rdef_string(mc.mime)};')
    if not mc.overlay or mc.relabel:
        resource(f'"META:L:DESC") #\'MLDC\' {rdef_string(mc.description)};')
        resource(f'"META:S:DESC") #\'MSDC\' {rdef_string(mc.title)};')
    if mc.app and not mc.overlay:
        resource(f'"META:PREF_APP") #\'MSIG\' {rdef_string(mc.app)};')
    if mc.plural and not mc.overlay:
        resource(f'"SEN:PLURAL") {rdef_string(mc.plural)};')
    if mc.extensions and not mc.overlay:
        # a comma separated list becomes one entry for each extension (as the MIME database keeps them)
        extensions = [e.strip() for e in mc.extensions.replace('\n', ',').split(',') if e.strip()]
        resource('"META:EXTENS") message {')
        out.append(',\n'.join(f'\t"extensions" = {rdef_string(e)}' for e in extensions))
        out.append('};')
    if mc.sniffer_rule and not mc.overlay:
        resource(f'"META:SNIFF_RULE") {rdef_string(one_line(mc.sniffer_rule))};')
    if mc.attributes:
        resource('"META:ATTR_INFO") message(233) {')
        body = []
        for key, fmt in (('name', lambda a: rdef_string(a.name)), ('public_name', lambda a: rdef_string(a.public)),
                         ('type', lambda a: f"'{a.type}'"), ('viewable', lambda a: boolean(a.viewable)),
                         ('editable', lambda a: boolean(a.editable)), ('searchable', lambda a: boolean(a.searchable)),
                         ('is_list', lambda a: boolean(a.is_list)), ('list_separator', lambda a: rdef_string(a.list_separator)),
                         ('width', lambda a: str(a.width)), ('alignment', lambda a: str(a.alignment)),
                         ('display_as', lambda a: rdef_string(a.display_as)),
                         # what the attribute is, in a sentence (the description of the slot): programs show it as the help of a field (Shoji's tooltips)
                         ('description', lambda a: rdef_string(a.description))):
            # "attr:" is the namespace of Haiku; what SEN adds to the attribute info has the prefix of SEN (Haiku may define
            # an attribute:searchable itself one day, with what meaning ever)
            field = f'SEN:{key}' if key in SEN_FIELDS else f'attr:{key}'
            for attribute in mc.attributes:
                body.append(f'\t"{field}" = {fmt(attribute)}')
        body.append(f'\t"type" = {rdef_string(mc.mime)}')
        out.append(',\n'.join(body))
        out.append('};')
        # the common values of the attributes that have an enum (the kinds of an event): keyed by the NAME of the attribute, not by position, and kept by the installer in an attribute of the
        # entry of the type of its own (SEN:ATTR:VALUES), where FileTypes does not touch it; see sento SenAttrValues.h
        valued = [a for a in mc.attributes if a.values]
        if valued:
            resource('"SEN:ATTR:VALUES") message(233) {')
            entries = []
            for a in valued:
                inner = ([f'\t\t"text" = {rdef_string(t)}' for t, m, v in a.values] + [f'\t\t"meaning" = {rdef_string(m)}' for t, m, v in a.values]
                         # (what is stored in place of the text, for all values or none: see sento SenAttrValues.h)
                         + ([f'\t\t"value" = {rdef_string(v or t)}' for t, m, v in a.values] if any(v for t, m, v in a.values) else [])
                         + [f'\t\t"description" = {rdef_string(d)}' for d in a.descriptions]
                         + [f'\t\t"allow_custom" = {boolean(a.allow_custom)}', f'\t\t"allow_multiple" = {boolean(a.allow_multiple)}'])
                entries.append(f"\t{rdef_string(a.name)} = message('SAvl') {{\n" + ',\n'.join(inner) + '\n\t}')
            out.append(',\n'.join(entries))
            out.append('};')
    if mc.config is not None:
        c = mc.config
        resource('"SEN:REL:CONFIG") message(233) {')
        entries = []
        if c['bidir'] is not None:
            entries.append(f'\t"SEN:bidir" = {boolean(c["bidir"])}')
        if c['dynamic']:
            entries.append('\t"SEN:dynamic" = true')
        if c['contained']:
            entries.append('\t"SEN:self" = true')
        if c['remote']:
            entries.append('\t"SEN:remote" = true')
        if c['inverse_only']:
            entries.append('\t"SEN:inverseOnly" = true')
        if c['lazy']:
            entries.append('\t"SEN:lazy" = true')
        if c['materialise_as']:
            entries.append(f'\t"SEN:materialiseAs" = {rdef_string(c["materialise_as"])}')
        if c['opens_source']:
            entries.append('\t"SEN:opensSource" = true')
        if c['folded_by']:
            entries.append(f'\t"SEN:foldedBy" = {rdef_string(c["folded_by"])}')
        if c['label']:
            entries.append("\t\"SEN:relation\" = message('SCrd') {\n\t\t\"SEN:REL:Label\" = " + rdef_string(c['label']) + '\n\t}')
        for key, field in (('source_types', 'SEN:sourceTypes'), ('source_attributes', 'SEN:sourceAttributes'), ('exclude_types', 'SEN:excludeSourceTypes'),
                           ('target_types', 'SEN:targetTypes'), ('exclude_target_types', 'SEN:excludeTargetTypes')):
            for type_name in [t.strip() for t in (c[key] or '').split(',') if t.strip()]:
                entries.append(f'\t"{field}" = {rdef_string(type_name)}')
        if c['group']:
            entries.append(f'\t"SEN:group" = {rdef_string(c["group"])}')
        if c['inverse_label']:
            fields = '\t\t"SEN:REL:Label" = ' + rdef_string(c['inverse_label'])
            # (what the opposite direction lists, where the types of the items have no name for it: the title of the folder of a relation)
            if c['inverse_plural']:
                fields += ',\n\t\t"SEN:PLURAL" = ' + rdef_string(c['inverse_plural'])
            entries.append("\t\"SEN:inverse\" = message('SCrd') {\n" + fields + '\n\t}')
        if c['kind_labels']:
            inner = ',\n'.join(f'\t\t{rdef_string(kind)} = {rdef_string(inverse)}' for kind, inverse in c['kind_labels'])
            entries.append("\t\"SEN:kindLabels\" = message('SCkl') {\n" + inner + '\n\t}')
        out.append(',\n'.join(entries))
        out.append('};')
    if mc.icon:
        resource('"META:ICON") #\'VICN\' array {')
        out.extend(hex_block(schema_dir, mc.icon))
        out.append('};')
    if mc.folder_icon:
        resource('"SEN:ICON:FOLDER") #\'VICN\' array {')
        out.extend(hex_block(schema_dir, mc.folder_icon))
        out.append('};')
    return '\n'.join(out) + '\n'


def render_ontology(sv):
    """The ontology itself: its metadata from the schema, as resources that the installer writes as attributes."""
    schema = sv.schema
    out = ['// Generated from the schema of the ontology by oni_gen.py: do not edit.',
           '// SPDX-License-Identifier: MIT',
           '// SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.', '']
    resources = [('BEOS:TYPE', '#\'MIMS\' "application/x-vnd.sen-labs.ontology"'),
                 ('SEN:onto:schema_url', rdef_string(annotation(schema, 'oni_schema_url', ''))),
                 ('SEN:onto:version', rdef_string(schema.version)),
                 ('SEN:onto:author', rdef_string(annotation(schema, 'oni_author', ''))),
                 ('SEN:onto:description', rdef_string(one_line(schema.description)))]
    if boolean(annotation(schema, 'oni_stable', False)) == 'true':
        resources.append(('SEN:onto:stable', 'true'))
    for n, (name, value) in enumerate(resources):
        out.append(f'resource({n}, "{name}") {value};')
    return '\n'.join(out) + '\n'


def namespace_of(schema):
    return re.sub(r'^sen_', '', schema.name)


def render_header(sv, classes, schema_file):
    schema = sv.schema
    ns = namespace_of(schema)
    out = ['/*', f' * Generated from {schema_file} by oni_gen.py: do not edit.',
           ' * SPDX-License-Identifier: MIT', ' * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.', ' */',
           '#pragma once', '', '#include <stdint.h>', '', '/**', f' * @file SenOnto{camel(ns)}.h',
           f' * @brief Attribute names and MIME types of the ontology "{schema.title}": use these instead of string literals.',
           ' */', f'namespace sen {{', 'namespace onto {', f'namespace {ns} {{', '', 'namespace attr {']
    for slot_name in schema.slots:
        if is_type_property(sv.get_slot(slot_name)):
            continue
        a = read_attribute(sv, slot_name)
        if a.description:
            out.append(f'/** {a.description} */')
        out.append(f'inline constexpr char k{camel(slot_name)}[] = "{a.name}";')
    out += ['}\t// namespace attr', '']
    indices = [e for s in schema.slots if not is_type_property(sv.get_slot(s)) for e in expand(read_attribute(sv, s)) if e.searchable]
    if indices:
        out += ['#pragma GCC diagnostic push', '#pragma GCC diagnostic ignored "-Wmultichar"', '',
                '/** An attribute that is queried and needs a BFS index on every volume (the type of the index is that of the attribute, a time is indexed as the integer that holds it: sen::IndexTypeOf() of SenAttributes.h). */',
                'struct Index {', '\tconst char* name;', '\tuint32_t    type;', '};',
                '/** The indices of this ontology: created by the ontology installer and by the SEN server on every mounted volume. */',
                'inline constexpr Index kIndices[] = {']
        out += [f"\t{{\"{a.name}\", '{a.type}'}}," if a.is_chunk else f"\t{{attr::k{camel(a.slot)}, '{a.type}'}},"
                for a in indices]
        out += ['};', 'inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);', '',
                '#pragma GCC diagnostic pop', '']
    # the enums of the schema: the common values of an attribute that is text (any other text is allowed too), with the Wikidata item that each stands for
    enums = getattr(schema, 'enums', None) or {}
    if enums:
        out += ['namespace values {', '/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */',
                'struct Value {', '\tconst char* text;', '\tconst char* wikidata;', '};']
        for enum_name, enum in enums.items():
            if enum.description:
                out.append(f'/** {one_line(enum.description)} */')
            entries = [f'\t{{"{text}", "{meaning}"}},' for text, meaning, stored in enum_values(enum)]
            out += [f'inline constexpr Value k{camel(enum_name)}[] = {{'] + entries + ['};',
                    f'inline constexpr unsigned k{camel(enum_name)}Count = sizeof(k{camel(enum_name)}) / sizeof(k{camel(enum_name)}[0]);']
        out += ['}\t// namespace values', '']
    out += ['namespace mime {']
    for mc in classes:
        out.append(f'/** {mc.title}: {mc.description} */')
        out.append(f'inline constexpr char k{mc.cls_name}[] = "{mc.mime}";')
    out += ['}\t// namespace mime', '', f'}}\t// namespace {ns}', '}\t// namespace onto', '}\t// namespace sen', '']
    return '\n'.join(out)


def rdef_path(rdef_dir, ontology, mc):
    if mc.supertype:
        return os.path.join(rdef_dir, ontology, mc.mime + '.rdef')
    supertype, leaf = mc.mime.split('/', 1)
    return os.path.join(rdef_dir, ontology, supertype, leaf + '.rdef')


def generate(schema_path, rdef_dir, header_dir):
    """Generate the artifacts of one schema; returns the list of files written."""
    schema_path = os.path.abspath(schema_path)
    schema_dir = os.path.dirname(schema_path)
    schema_file = os.path.relpath(schema_path, os.path.dirname(schema_dir))
    sv = SchemaView(schema_path)
    ontology = namespace_of(sv.schema)
    all_attributes(sv)                       # consistency check across the schema and its imports
    classes = read_classes(sv, schema_dir)
    written = {}
    for mc in classes:
        written[rdef_path(rdef_dir, ontology, mc)] = render_rdef(mc, schema_file, schema_dir)
    written[os.path.join(rdef_dir, ontology, 'ontology.rdef')] = render_ontology(sv)
    if header_dir:
        written[os.path.join(header_dir, f'SenOnto{camel(ontology)}.h')] = render_header(sv, classes, schema_file)
    return written


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('schemas', nargs='+')
    parser.add_argument('--rdef-dir', required=True, help='where the ontology folders are written')
    parser.add_argument('--header-dir', help='where the C++ headers are written')
    parser.add_argument('--check', action='store_true', help='write nothing, fail if a file differs from what would be written')
    args = parser.parse_args(argv)
    stale = 0
    for schema in args.schemas:
        try:
            files = generate(schema, args.rdef_dir, args.header_dir)
        except SchemaError as e:
            print(f'{schema}: {e}', file=sys.stderr)
            return 1
        for path, text in sorted(files.items()):
            if args.check:
                current = open(path).read() if os.path.exists(path) else None
                if current != text:
                    print(f'out of date: {path}', file=sys.stderr)
                    stale += 1
            else:
                os.makedirs(os.path.dirname(path), exist_ok=True)
                with open(path, 'w') as f:
                    f.write(text)
    return 1 if stale else 0


if __name__ == '__main__':
    sys.exit(main())
