/*
 * Generated from schema/sen-sourcecode.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoSourcecode.h
 * @brief Attribute names and MIME types of the ontology "SEN Source Code": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace sourcecode {

namespace attr {
/** Include path as written in the source file. */
inline constexpr char kIncludePath[] = "SEN:REL:includePath";
/** Whether this is a global/system include (angle brackets) rather than a local one. */
inline constexpr char kIncludeGlobal[] = "SEN:REL:includeGlobal";
}	// namespace attr

namespace mime {
/** Source Include: An include or import dependency on another source file. */
inline constexpr char kSourceInclude[] = "relation/x-vnd.sen-labs.relation.sourcecode.include";
/** Source Code: Source code file in any programming language. */
inline constexpr char kSourceCodeFile[] = "text/x-source-code";
}	// namespace mime

}	// namespace sourcecode
}	// namespace onto
}	// namespace sen
