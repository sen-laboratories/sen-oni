#!/bin/bash
#
# SPDX-License-Identifier: MIT
# SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
#
# Installs ontologies: their MIME types (the .rdef or compiled .rsrc files of an ontology folder) and the placeholder file of each
# ontology in the SEN configuration, which is related to the MIME types that it provides (by the SEN server).
#
# In a package this is the command sen_oni. Ontology packages bring their ontologies as folders in data/sen/ontologies, which this
# script puts into the MIME database of the user:
#
#   sen_oni --update [--force]          makes the installed ontologies match the ontology folders that packages provide: new and
#                                       changed ones are installed, those whose package is gone are removed. The SEN server runs this
#                                       when it starts and when packages change.
#   sen_oni [install] <folder>...       installs the given ontology folders (from a source tree: ontologies/core, ontologies/*)
#   sen_oni --remove <ontology>...      removes ontologies and the MIME types that no other installed ontology provides
#   sen_oni --list                      lists the installed ontologies

set -e

# (the SEN server starts this script with system() from a process without PATH: bash then has a default of its own, but does not export it, and the programs
# that it starts look in no folder: xargs did not find md5sum, every sum of a folder was the sum of nothing, and an update could not tell a changed ontology)
export PATH="${PATH:+$PATH:}/boot/home/config/non-packaged/bin:/boot/home/config/bin:/boot/system/non-packaged/bin:/boot/system/bin"

# the MIME type installer: built into bin/ of the repository, or the command of the package
ONI_ROOT=$(cd "$(dirname "$0")/.." && pwd)
if [ -x "$ONI_ROOT/bin/mime" ] && [ -d "$ONI_ROOT/schema" ]; then
    SEN_MIME="$ONI_ROOT/bin/mime"
else
    SEN_MIME=sen_mime
fi

# SEN config (the home folder is not always set when packages run scripts: ask the system)
SETTINGS=$(finddir B_USER_SETTINGS_DIRECTORY)
SEN_CONFIG_ONTO=$SETTINGS/sen/ontologies
# What is installed from where is in the placeholder of the ontology (with the attributes of the ontology): SEN:onto:source is the folder,
# SEN:onto:sum tells when it changed (and is only there when the installation was complete), the MIME types that the ontology provides
# are the targets of its relations (sen_mime provides).
ATTR_SOURCE=SEN:onto:source
ATTR_SUM=SEN:onto:sum

oni_output=$(mktemp -d "${TMPDIR:-/tmp}/oni.XXXXXX")
trap 'rm -rf "$oni_output"' EXIT
mkdir -p "$SEN_CONFIG_ONTO"

# folders with ontologies from packages (installed for the system or for the user), and the same non-packaged
function provided_folders()
{
    local dir
    for dir in B_SYSTEM_DATA_DIRECTORY B_USER_DATA_DIRECTORY B_SYSTEM_NONPACKAGED_DATA_DIRECTORY B_USER_NONPACKAGED_DATA_DIRECTORY; do
        echo "$(finddir $dir)/sen/ontologies"
    done
}

# the MIME types of the ontology that is installed, one per line, and its supertypes
types_file=
supertypes_file=

function create_mime_type()
{
    local file=$1
    local rsrc_path=$file
    if [ "${file##*.}" = rdef ]; then
        local type_name=$(basename --suffix=.rdef "$file")
        rsrc_path=$oni_output/$(dirname "$file")/$type_name.rsrc
        mkdir -p "$(dirname "$rsrc_path")" && rc -o "$rsrc_path" "$file" || return 1
    fi

    local install_out
    install_out=$("$SEN_MIME" install "$rsrc_path") || { echo "$install_out"; return 1; }
    echo "$install_out"
    # remember the type for the relations of the ontology: not a supertype (entity, relation,...), which is a folder in the
    # MIME database that holds the types of all ontologies, so a relation to it would show them all
    echo "$install_out" | sed -n 's/^successfully installed MIME type \(.*\/.*\)\.$/\1/p' >> $types_file
    # (older installers related the ontology to its supertypes, too: those relations are removed below)
    echo "$install_out" | sed -n 's/^successfully installed MIME type \([^\/]*\)\.$/\1/p' >> $supertypes_file
}

# the ontology and type files of a folder: .rdef from a source tree, .rsrc from a package (the first has precedence)
function type_files()
{
    local folder=$1 depth=$2 ext
    for ext in rdef rsrc; do
        if [ "$depth" = top ]; then
            find "$folder" -maxdepth 1 -type f -name "*.$ext" | sort
        else
            # (the folder types/ holds the semantic types, which are no MIME types)
            find "$folder" -mindepth 2 -type f -name "*.$ext" -not -path "$folder/types/*" | sort
        fi
    done
}

function get_attr()
{
    # $1: attribute, $2: placeholder
    catattr -d "$1" "$2" 2>/dev/null || true
}

function set_attr()
{
    addattr -t string "$1" "$3" "$2"
}

# The entities of an ontology are templates of the New menu of the file manager (a submenu with the name of the ontology), so that people can make
# objects of the new types at once. A template is an empty file of the type; ours have SEN:onto:template, which is how they are found when the
# ontology is removed (templates that people made or changed themselves are left alone).
ATTR_TEMPLATE=SEN:onto:template
TEMPLATES="$SETTINGS/Tracker/Tracker New Templates"

function template_folder()
{
    local name=$1
    echo "$TEMPLATES/$(echo "${name:0:1}" | tr '[:lower:]' '[:upper:]')${name:1}"
}

function add_templates()
{
    local ontology_name=$1 types=$2
    local folder mime_type description
    folder=$(template_folder "$ontology_name")
    while read -r mime_type; do
        case "$mime_type" in entity/*) ;; *) continue;; esac
        # (the name that people read: the short description of the type)
        description=$(catattr -d META:S:DESC "$SETTINGS/mime_db/$mime_type" 2>/dev/null || true)
        [ -n "$description" ] || description=${mime_type#*/x-vnd.sen-labs.entity.}
        if [ ! -d "$folder" ]; then
            mkdir -p "$folder"
            addattr -t bool _trk/_template_submenu 1 "$folder" 2>/dev/null || true
            addattr -t string $ATTR_TEMPLATE "$ontology_name" "$folder" 2>/dev/null || true
        fi
        if [ -e "$folder/$description" ]; then
            # (a template of ours follows the type: one that has the wrong type, e.g. from an older installer, is corrected; one that people made themselves is left alone)
            if [ "$(get_attr $ATTR_TEMPLATE "$folder/$description")" = "$ontology_name" ] \
                    && [ "$(get_attr BEOS:TYPE "$folder/$description")" != "$mime_type" ]; then
                addattr -t mime BEOS:TYPE "$mime_type" "$folder/$description"
                echo "  template corrected: $description"
            fi
            continue
        fi
        touch "$folder/$description"
        addattr -t mime BEOS:TYPE "$mime_type" "$folder/$description"
        addattr -t string $ATTR_TEMPLATE "$ontology_name" "$folder/$description"
        echo "  template: $description"
    done < "$types"
}

# Haiku makes a template of its own for some types it knows (People: "Person" for application/x-person). When an ontology relabels such a type (the
# Contact), the template follows the new name, so that the New menu does not offer two Persons. Only a template that has the stock name and the type is
# renamed (not ours, not one that people named themselves, and not when a template of the new name exists). Entries: <MIME type>|<name Haiku gave it>.
LEGACY_TEMPLATES=("application/x-person|Person")

function rename_legacy_templates()
{
    local entry mime_type old_name new_name file
    [ -d "$TEMPLATES" ] || return 0
    for entry in "${LEGACY_TEMPLATES[@]}"; do
        mime_type=${entry%%|*}
        old_name=${entry#*|}
        file=$TEMPLATES/$old_name
        [ -f "$file" ] || continue
        new_name=$(get_attr META:S:DESC "$SETTINGS/mime_db/$mime_type")
        { [ -n "$new_name" ] && [ "$new_name" != "$old_name" ] && [ ! -e "$TEMPLATES/$new_name" ]; } || continue
        [ "$(get_attr BEOS:TYPE "$file")" = "$mime_type" ] || continue
        [ -z "$(get_attr $ATTR_TEMPLATE "$file")" ] || continue
        mv "$file" "$TEMPLATES/$new_name" && echo "  template renamed: $old_name -> $new_name"
    done
    return 0
}

function remove_templates()
{
    local ontology_name=$1
    local folder file
    folder=$(template_folder "$ontology_name")
    [ -d "$folder" ] || return 0
    for file in "$folder"/*; do
        if [ -f "$file" ] && [ "$(get_attr $ATTR_TEMPLATE "$file")" = "$ontology_name" ]; then rm -f "$file"; fi
    done
    # (the folder goes when it is empty and is ours)
    if [ "$(get_attr $ATTR_TEMPLATE "$folder")" = "$ontology_name" ]; then
        rmdir "$folder" 2>/dev/null || true
    fi
}

# Ontologies that were installed before there were templates get them once (a template that people delete is not made again at every update).
ATTR_TEMPLATES_DONE=SEN:onto:templates

function ensure_templates()
{
    local ontology_name=$1 placeholder=$SEN_CONFIG_ONTO/$1
    [ -n "$(get_attr $ATTR_TEMPLATES_DONE "$placeholder")" ] && return 0
    local list=$oni_output/$ontology_name.provided
    "$SEN_MIME" provides "$placeholder" > "$list" 2>/dev/null || return 0
    add_templates "$ontology_name" "$list" && set_attr $ATTR_TEMPLATES_DONE "$placeholder" 1
}

# The semantic types of an ontology (types/*.rdef: what a file means, org.sen-labs.paper) are not in the MIME database: the registry of SEN reads them from
# the folder types/ of the ontologies in the data folders (see docs/semantic-types.md). A package brings them compiled, in its own ontology folder. From
# a source tree they are compiled into the folder of the non-packaged data, which is also what is removed again with the ontology.
function nonpackaged_types_folder()
{
    echo "$(finddir B_USER_NONPACKAGED_DATA_DIRECTORY)/sen/ontologies/$1/types"
}

function install_semantic_types()
{
    local folder=${1%/} ontology_name=$2
    [ -d "$folder/types" ] || return 0
    case "$folder" in */sen/ontologies/*) return 0;; esac   # (from a package: the registry reads them there)
    local target file
    target=$(nonpackaged_types_folder "$ontology_name")
    rm -rf "$target"
    mkdir -p "$target"
    for file in "$folder"/types/*.rdef; do
        [ -f "$file" ] || continue
        rc -o "$target/$(basename --suffix=.rdef "$file").rsrc" "$file" || return 1
        echo "  semantic type: $(basename --suffix=.rdef "$file")"
    done
    for file in "$folder"/types/*.rsrc; do
        [ -f "$file" ] && cp "$file" "$target/"
    done
    return 0
}

# Whether the MIME types of an ontology folder are all in the MIME database (a type that was removed, e.g. by an interrupted removal of the ontology,
# is installed again by the next update, though the folder did not change).
function types_present()
{
    local folder=${1%/} file rel
    while read -r file; do
        [ -n "$file" ] || continue
        rel=${file#$folder/}
        [ "$rel" = ontology.rsrc ] && continue
        [ -e "$SETTINGS/mime_db/${rel%.rsrc}" ] || return 1
    done <<< "$(find "$folder" -type f -name '*.rsrc' -not -path "$folder/types/*")"
    return 0
}

function folder_sum()
{
    # (the number says how the types are installed: a new one makes the installed ontologies be installed again, e.g. 2: the plural of the entity types is written)
    # (one md5sum for all the files of the folder, not one process for each: the lines are the same)
    (echo "installer 2"; cd "$1" && find . -type f -print0 | sort -z | xargs -0 md5sum) | md5sum | cut -d' ' -f1
}

function install_ontology()
{
    local folder=${1%/}
    local ontology_name=$(basename $folder)
    types_file=$oni_output/$ontology_name.types
    supertypes_file=$oni_output/$ontology_name.supertypes
    : > $types_file
    : > $supertypes_file

    # (taken before the files are read: a package that is activated right now changes the folder, and the next update then installs it again)
    local sum
    sum=$(folder_sum "$folder")

    echo creating ontology $ontology_name from $folder...

    # (the types that an earlier version of the ontology provided, to remove those that it does not provide any more)
    local previous=$oni_output/$ontology_name.previous
    "$SEN_MIME" provides "$SEN_CONFIG_ONTO/$ontology_name" > "$previous" 2>/dev/null || : > "$previous"

    # The descriptor of the ontology itself is ontology.rdef/.rsrc, not a MIME type
    local descriptor=
    local file
    # (the lists are read first: nothing in the loops may take from them, and a list that is empty is noticed below)
    local top_files sub_files
    # (no process substitution: Haiku has no /dev/fd, bash uses named pipes for it, and the lists of two ontologies ran into each other: one lost its ontology.rsrc and
    # could not be registered; a here-string of the output is read through an ordinary pipe)
    mapfile -t top_files <<< "$(type_files "$folder" top)"
    mapfile -t sub_files <<< "$(type_files "$folder" sub)"
    local expected=0 processed=0

    # First, process the files in the top-level directory to create any super types first
    for file in "${top_files[@]}"; do
        [ -n "$file" ] || continue
        case "$(basename "$file")" in
            ontology.rdef|ontology.rsrc) descriptor=$file; continue;;
        esac
        expected=$((expected + 1))
        echo "  $file ..."
        create_mime_type "$file" </dev/null || { echo "Aborting $ontology_name."; return 1; }
        processed=$((processed + 1))
    done

    # Then, process the files in subdirectories only
    for file in "${sub_files[@]}"; do
        [ -n "$file" ] || continue
        expected=$((expected + 1))
        echo "  $file ..."
        create_mime_type "$file" </dev/null || { echo "Aborting $ontology_name."; return 1; }
        processed=$((processed + 1))
    done

    install_semantic_types "$folder" "$ontology_name" || { echo "Aborting $ontology_name."; return 1; }

    echo registering ontology in SEN configuration...

    # the ontology is a placeholder file with the attributes of the ontology (also replaces what older installers made: a folder)
    # (an existing file stays, so that its relations stay valid)
    local sen_onto_path=$SEN_CONFIG_ONTO/$ontology_name
    [ -d "$sen_onto_path" ] && rm -rf "$sen_onto_path"
    [ -e "$sen_onto_path" ] || touch "$sen_onto_path"
    # the type and the metadata of the ontology (from its schema) are resources of ontology.rdef: they become its attributes
    local descriptor_rsrc=$descriptor
    if [ "${descriptor##*.}" = rdef ]; then
        descriptor_rsrc=$oni_output/$ontology_name.rsrc
        rc -o "$descriptor_rsrc" "$descriptor" || return 1
    fi
    resattr -o $sen_onto_path "$descriptor_rsrc" || return 1
    # (complete again when everything below has worked)
    rmattr $ATTR_SUM "$sen_onto_path" 2>/dev/null || true
    set_attr $ATTR_SOURCE "$sen_onto_path" "$folder"

    # the ontology provides its MIME types: navigate from the ontology to a type (and open it in FileTypes). This needs the SEN
    # server (it stores the relations): without it run this again later, relating twice does no harm.
    echo adding the entities to the templates...
    rename_legacy_templates
    if add_templates "$ontology_name" "$types_file"; then
        set_attr $ATTR_TEMPLATES_DONE "$sen_onto_path" 1
    else
        echo "  could not add all templates."
    fi

    echo relating the ontology to its MIME types...
    local mime_type related=1
    # (a type that was not processed, whatever the reason: the ontology is not complete, the next update does it again)
    # (an ontology that has semantic types only has no MIME types)
    if [ $processed -ne $expected ] || { [ $processed -eq 0 ] && ! compgen -G "$folder/types/*" >/dev/null; }; then
        echo "  only $processed of $expected types were processed."
        related=0
    fi
    while read -r mime_type; do
        "$SEN_MIME" relate "$sen_onto_path" "$mime_type" defines "defined by" || {
            echo "  could not relate $ontology_name to $mime_type, is the SEN server running?"
            related=0
        }
    done < $types_file
    # the types of an earlier version that are gone (renamed, or now semantic types): only when the ontology is complete, and not if another provides them
    if [ $related = 1 ]; then
        while read -r mime_type; do
            [ -n "$mime_type" ] || continue
            grep -qxF "$mime_type" "$types_file" && continue
            # (files of the type are not touched: they keep it, and a query for BEOS:TYPE finds them)
            echo "  $mime_type is not provided by $ontology_name any more (files of that type keep it)."
            remove_template_of_type "$ontology_name" "$mime_type"
            drop_type "$sen_onto_path" "$mime_type"
        done < "$previous"
    fi
    # not to supertypes: they are folders with the types of all ontologies. Relations that an older installer made are removed.
    while read -r mime_type; do
        "$SEN_MIME" unrelate "$sen_onto_path" "$mime_type" 2>/dev/null || true
    done < $supertypes_file

    # complete: without the sum (no server, so no relations) the next update installs the ontology again
    if [ $related = 1 ]; then
        set_attr $ATTR_SUM "$sen_onto_path" "$sum"
    else
        echo "  $ontology_name is not complete, it is installed again by the next update."
    fi

    echo "Done: $ontology_name."
}

# Takes one MIME type out of an ontology: the relation of the ontology to it goes, and the type itself unless another installed ontology provides it, too (it stays
# with the types of the others).
function drop_type()
{
    local placeholder=$1 mime_type=$2 other kept=
    "$SEN_MIME" unrelate "$placeholder" "$mime_type" 2>/dev/null || true
    for other in "$SEN_CONFIG_ONTO"/*; do
        [ -f "$other" ] && [ "$other" != "$placeholder" ] || continue
        if "$SEN_MIME" provides "$other" 2>/dev/null | grep -qxF "$mime_type"; then kept=1; break; fi
    done
    if [ -z "$kept" ]; then
        "$SEN_MIME" uninstall "$mime_type" || true
    else
        echo "  $mime_type stays: another ontology provides it, too."
    fi
}

# The template of a type that the ontology made (not one that people made or changed) goes with the type.
function remove_template_of_type()
{
    local ontology_name=$1 mime_type=$2 folder file
    folder=$(template_folder "$ontology_name")
    [ -d "$folder" ] || return 0
    for file in "$folder"/*; do
        if [ -f "$file" ] && [ "$(get_attr $ATTR_TEMPLATE "$file")" = "$ontology_name" ] && [ "$(get_attr BEOS:TYPE "$file")" = "$mime_type" ]; then
            rm -f "$file"
            echo "  template removed: $(basename "$file")"
        fi
    done
}

# Removes an ontology, and the MIME types of it that no other installed ontology provides (they stay with the types of the others).
function remove_ontology()
{
    local ontology_name=$1
    local placeholder=$SEN_CONFIG_ONTO/$ontology_name
    if [ ! -e "$placeholder" ]; then
        echo "ontology $ontology_name is not installed." >&2
        return 1
    fi
    echo removing ontology $ontology_name...
    # (an interrupted removal - the server restarts while packages are updated - must not look complete: without the sum the next update installs the
    # ontology again if its package is there, and finishes the removal if it is not)
    rmattr $ATTR_SUM "$placeholder" 2>/dev/null || true

    local mime_type types
    types=$("$SEN_MIME" provides "$placeholder" 2>/dev/null || true)
    while read -r mime_type; do
        [ -n "$mime_type" ] || continue
        drop_type "$placeholder" "$mime_type"
    done <<< "$types"
    remove_templates "$ontology_name"
    # (the semantic types that were compiled from a source tree)
    case "$(get_attr $ATTR_SOURCE "$placeholder")" in
        */sen/ontologies/*) ;;
        *) rm -rf "$(nonpackaged_types_folder "$ontology_name")"; rmdir "$(dirname "$(nonpackaged_types_folder "$ontology_name")")" 2>/dev/null || true;;
    esac
    rm -f "$placeholder"
    echo "Removed: $ontology_name."
}

# The file manager saves the columns of a folder when it has shown it and does not use the defaults after that: the folder of the ontologies would keep
# the columns of an older version (without the attributes of the type of an ontology). The columns are removed once for each version of the layout.
ONTOLOGY_VIEW_VERSION=3

function reset_folder_view()
{
    local current
    current=$(catattr -d SEN:view:version "$SEN_CONFIG_ONTO" 2>/dev/null || true)
    [ "$current" = "$ONTOLOGY_VIEW_VERSION" ] && return 0
    local attribute
    for attribute in _trk/columns_le _trk/columns; do
        rmattr "$attribute" "$SEN_CONFIG_ONTO" 2>/dev/null || true
    done
    addattr -t string SEN:view:version "$ONTOLOGY_VIEW_VERSION" "$SEN_CONFIG_ONTO" 2>/dev/null || true
}

# A notification (the notification server of Haiku, the command `notify`) that the ontologies are being updated: it takes a while, and the user should not restart SEN or Haiku meanwhile. The same message
# id replaces the notification, so it shows the progress and then says that it is done. Nothing is said when the ontologies are up to date (the update runs after every package change).
function notify_update()
{
    local type=$1 message=$2 progress=$3 icon="" candidate
    command -v notify >/dev/null 2>&1 || return 0
    # the oni of SEN Ontology Native Interface: a file of the package (data/sen_oni/oni.png), or of the source tree (assets/images)
    for candidate in "$ONI_ROOT/data/sen_oni/oni.png" "$(finddir B_SYSTEM_DATA_DIRECTORY)/sen_oni/oni.png" "$(finddir B_USER_DATA_DIRECTORY)/sen_oni/oni.png" "$ONI_ROOT/assets/images/oni.png"; do
        [ -f "$candidate" ] && { icon=$candidate; break; }
    done
    local iconArgs=()
    [ -n "$icon" ] && iconArgs=(--icon "$icon")
    if [ "$type" = progress ]; then
        notify --type progress --progress "$progress" --group SEN --title "Updating the ontologies of SEN" --messageID sen-oni-update "${iconArgs[@]}" "$message" >/dev/null 2>&1 || echo "the notification could not be shown (notify exit $?)" >&2
    else
        notify --type "$type" --timeout 8 --group SEN --title "Updating the ontologies of SEN" --messageID sen-oni-update "${iconArgs[@]}" "$message" >/dev/null 2>&1 || echo "the notification could not be shown (notify exit $?)" >&2
    fi
}

# What the installed ontologies depend on, as one number: the ontology folders of the packages (names, sizes, times), the placeholders of the installed ontologies, the MIME types of SEN that are in the
# database of the user, and this script. After a complete update the number is kept: an update that finds the same number has nothing to do (it costs a fraction of a second instead of seconds, which matters
# because the server repeats the update for a while after every package change). `--update --force` does the whole check anyway.
SIGNATURE_FILE=$SETTINGS/sen/ontologies-update.signature
FORCE_UPDATE=0
UPDATE_FAILED=0

function update_signature()
{
    {
        echo "oni signature 1"
        ls -l --time-style=+%s "$0" 2>/dev/null
        local dir
        # no process substitution here: Haiku has no /dev/fd, bash uses named pipes, and inside this
        # pipeline the update hung for good (md5sum waiting for a writer that waited for the reader)
        for dir in $(provided_folders); do
            [ -d "$dir" ] && ls -lR --time-style=+%s "$dir" 2>/dev/null
        done
        ls -l --time-style=+%s "$SEN_CONFIG_ONTO" 2>/dev/null
        ls -1d "$SETTINGS"/mime_db/*/x-vnd.sen-labs.* "$SETTINGS"/mime_db/x-vnd.sen-labs.* 2>/dev/null
        true
    } | md5sum | cut -d' ' -f1
}

# The check of the installed ontologies can take a while even when nothing has to be installed (the sums of the folders, the types): if it takes longer than a second, a notification says what is going on,
# and when it is done, that the ontologies are up to date. A check that is quicker says nothing. The update runs again and again for a while after a package changed (the server repeats it, as a package is
# activated some seconds after its file appears): the notice is made once in two minutes, not for each of those runs.
function update_ontologies()
{
    local finished=/tmp/sen_oni.$$.finished shown=/tmp/sen_oni.$$.shown stamp=/tmp/sen_oni.check-notice
    # (taken BEFORE the folders are read, and kept after the update: a package that is activated while the update runs changes the folders after they were read, and a
    # signature taken at the end would say that the new folders were done; the update after the activation of a package found the old folders and then kept the new
    # signature, so the new types were never installed)
    local signature
    signature=$(update_signature)
    # (nothing has changed since the last complete update: there is nothing to do)
    if [ "$FORCE_UPDATE" != 1 ] && [ -f "$SIGNATURE_FILE" ] && [ "$(cat "$SIGNATURE_FILE")" = "$signature" ]; then
        return 0
    fi
    rm -f "$finished" "$shown"
    ( for _ in 1 2 3 4 5 6 7 8 9 10; do
          sleep 0.1
          { [ -e "$finished" ] || [ -e "$finished.installed" ]; } && exit 0
      done
      if [ -e "$stamp" ] && [ -z "$(find "$stamp" -mmin +2 2>/dev/null)" ]; then
          exit 0		# (a notice of an earlier check is still current)
      fi
      touch "$stamp" "$shown"
      notify_update progress "Checking the installed ontologies. Please do not restart SEN or Haiku until this is done." 0.0 ) &
    local timer=$!

    _update_ontologies "$finished"

    touch "$finished"
    wait $timer 2>/dev/null
    [ -e "$shown" ] && [ ! -e "$finished.installed" ] && notify_update information "The ontologies are up to date."
    rm -f "$finished" "$shown" "$finished.installed"
    # (only a complete update is kept: one that could not install an ontology is tried again by the next)
    if [ "$UPDATE_FAILED" = 0 ]; then
        echo "$signature" > "$SIGNATURE_FILE"
    else
        rm -f "$SIGNATURE_FILE"
    fi
}

function _update_ontologies()
{
    local finished=$1
    reset_folder_view

    local present=" " dir folder name todo=()

    # new and changed ontologies from packages
    while read -r dir; do
        [ -d "$dir" ] || continue
        for folder in "$dir"/*; do
            [ -f "$folder/ontology.rsrc" ] || [ -f "$folder/ontology.rdef" ] || continue
            name=${folder%/}; name=${name##*/}
            present="$present$name "
            if [ -e "$SEN_CONFIG_ONTO/$name" ] && [ "$(get_attr $ATTR_SUM "$SEN_CONFIG_ONTO/$name")" = "$(folder_sum "$folder")" ] \
                    && { [ -f "$folder/ontology.rdef" ] || types_present "$folder"; }; then
                ensure_templates "$name" || true
                rename_legacy_templates
                continue
            fi
            todo+=("$folder")
        done
    done <<< "$(provided_folders)"

    local total=${#todo[@]} index=0
    if [ $total -gt 0 ]; then
        touch "$finished.installed"		# (this has its own notifications: the one of the check is not wanted any more)
        notify_update progress "$total ontologies are installed or updated. This takes a while: please do not restart SEN or Haiku until it is done." 0
    fi
    for folder in "${todo[@]}"; do
        name=${folder%/}; name=${name##*/}
        notify_update progress "$name ($((index + 1)) of $total). Please do not restart SEN or Haiku until this is done." "$(awk "BEGIN { printf \"%.2f\", $index / $total }")"
        index=$((index + 1))
        # (one that cannot be installed does not keep the others from it: it has no sum, so the next update tries it again)
        install_ontology "$folder" || { echo "$name could not be installed, it is tried again by the next update."; UPDATE_FAILED=1; }
    done
    if [ $total -gt 0 ]; then
        notify_update information "The ontologies are up to date."
    fi

    # ontologies whose package is gone (those installed from a source tree stay)
    local placeholder source gone=()
    for placeholder in "$SEN_CONFIG_ONTO"/*; do
        [ -f "$placeholder" ] || continue
        name=${placeholder##*/}
        case "$present" in *" $name "*) continue;; esac
        source=$(get_attr $ATTR_SOURCE "$placeholder")
        case "$source" in
            */sen/ontologies/*) gone+=("$name");;
        esac
    done
    # (packages are changed one after the other: what is gone may be back a moment later, so it is looked at again before the types are removed)
    if [ ${#gone[@]} -gt 0 ]; then
        sleep 3
        for name in "${gone[@]}"; do
            ontology_provided "$name" || remove_ontology "$name"
        done
    fi
}

# Whether a package provides the ontology (its folder is in one of the data folders).
function ontology_provided()
{
    local dir
    while read -r dir; do
        { [ -f "$dir/$1/ontology.rsrc" ] || [ -f "$dir/$1/ontology.rdef" ]; } && return 0
    done <<< "$(provided_folders)"
    return 1
}

function list_ontologies()
{
    local placeholder name
    for placeholder in "$SEN_CONFIG_ONTO"/*; do
        [ -f "$placeholder" ] || continue
        name=${placeholder##*/}
        echo "$name  ($("$SEN_MIME" provides "$placeholder" 2>/dev/null | wc -l | tr -d ' ') types, from $(get_attr $ATTR_SOURCE "$placeholder"))"
    done
}

function usage()
{
    echo "usage: $(basename "$0") [install] <ontology folder>...   e.g. ontologies/core, or ontologies/* for all" >&2
    echo "       $(basename "$0") --update | --list | --remove <ontology>..." >&2
}

if [ $# -eq 0 ]; then
    usage
    exit 1
fi

case "$1" in
    --update)
        [ "${2:-}" = --force ] && FORCE_UPDATE=1
        update_ontologies; exit 0;;
    --list) list_ontologies; exit 0;;
    --remove)
        shift
        [ $# -gt 0 ] || { usage; exit 1; }
        for ontology in "$@"; do remove_ontology "$ontology" || true; done
        exit 0;;
    install) shift;;
    -h|--help) usage; exit 0;;
esac

installed=0
for ontology in "$@"; do
    if [ ! -d "$ontology" ] || { [ ! -f "$ontology/ontology.rdef" ] && [ ! -f "$ontology/ontology.rsrc" ]; }; then
        echo "skipping $ontology: not an ontology folder (there is no ontology.rdef in it)." >&2
        continue
    fi
    install_ontology "$ontology" || exit 1
    installed=$((installed + 1))
done

if [ $installed -eq 0 ]; then
    echo "nothing installed." >&2
    exit 1
fi
exit 0
