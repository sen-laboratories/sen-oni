/*
 * Generated from schema/sen-temporal.yaml by oni_gen.py: do not edit.
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2024-2026 SEN Labs e.U.
 */
#pragma once

#include <stdint.h>

/**
 * @file SenOntoTemporal.h
 * @brief Attribute names and MIME types of the ontology "SEN Temporal": use these instead of string literals.
 */
namespace sen {
namespace onto {
namespace temporal {

namespace attr {
/** Title of the event. */
inline constexpr char kTitle[] = "dc:title";
/** Notes or description for the event. */
inline constexpr char kDescription[] = "dc:description";
/** Kind of event (e.g., birthday, meeting, phone call). */
inline constexpr char kEventType[] = "SEN:eventType";
/** Start date and time. */
inline constexpr char kStartDate[] = "schema:startDate";
/** End date and time. */
inline constexpr char kEndDate[] = "schema:endDate";
/** Approximate start date in EDTF format (e.g., 1994?, 1994-05~, 202X). */
inline constexpr char kStartDateEdtf[] = "SEN:startDateEdtf";
/** Approximate end date in EDTF format (left empty for exact end times). */
inline constexpr char kEndDateEdtf[] = "SEN:endDateEdtf";
/** Event duration in ISO 8601 format (e.g., PT2H, P3D). */
inline constexpr char kDuration[] = "schema:duration";
/** Unique event identifier (UID) from the calendar file. */
inline constexpr char kUid[] = "dc:identifier";
/** Event location as written in the calendar file. */
inline constexpr char kLocation[] = "schema:location";
/** Event organizer, formatted as Name <email>. */
inline constexpr char kOrganizer[] = "schema:organizer";
/** Event status from the calendar file (confirmed, tentative, cancelled). */
inline constexpr char kEventStatus[] = "schema:eventStatus";
/** Whether the event is in person, online, or both. */
inline constexpr char kAttendanceMode[] = "schema:eventAttendanceMode";
/** Event web page URL. */
inline constexpr char kUrl[] = "schema:url";
/** Link to join the online meeting. */
inline constexpr char kMeetingUrl[] = "SEN:meetingUrl";
/** Online meeting service (Zoom, Google Meet, Teams, etc.). */
inline constexpr char kMeetingType[] = "SEN:meetingType";
/** iCalendar recurrence rule (e.g., FREQ=WEEKLY;BYDAY=MO), kept in sync with Repeats. */
inline constexpr char kRecurrence[] = "SEN:recurrence";
/** Human-readable recurrence summary (e.g., every week on Monday). */
inline constexpr char kRepeats[] = "schema:repeatFrequency";
/** Attendees listed in the calendar file. */
inline constexpr char kAttendees[] = "schema:attendee";
/** Response to the invitation (accepted, declined, tentative, etc.). */
inline constexpr char kResponse[] = "SEN:REL:Response";
/** Specific occurrence in a recurring series (RECURRENCE-ID). */
inline constexpr char kRecurrenceId[] = "SEN:REL:RecurrenceId";
/** Number of events in the calendar. */
inline constexpr char kEventCount[] = "SEN:eventCount";
/** Allen interval relation (before, meets, overlaps, during, etc.). */
inline constexpr char kAllen[] = "SEN:REL:Allen";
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
	{attr::kStartDate, 'TIME'},
	{attr::kEndDate, 'TIME'},
	{attr::kUid, 'CSTR'},
	{attr::kEventStatus, 'CSTR'},
	{attr::kMeetingType, 'CSTR'},
};
inline constexpr unsigned kIndexCount = sizeof(kIndices) / sizeof(kIndices[0]);

#pragma GCC diagnostic pop

namespace values {
/** A common value: the text that is stored, and the Wikidata item that it stands for (empty if none). */
struct Value {
	const char* text;
	const char* wikidata;
};
/** Common event types mapped to Wikidata. Offered as suggestions; any custom text is allowed. */
inline constexpr Value kEventType[] = {
	{"Anniversary", "Q238907"},
	{"Ceremony", "Q2659904"},
	{"Party", "Q200538"},
	{"Birthday", "Q47223"},
	{"Wedding anniversary", "Q2005510"},
	{"Jubilee", "Q1908864"},
	{"Death anniversary", "Q1208945"},
	{"Wedding", "Q119639"},
	{"Funeral", "Q201559"},
	{"Graduation", "Q1928923"},
	{"Baptism", "Q35856"},
	{"Dinner party", "Q1753443"},
	{"Housewarming", "Q1206109"},
	{"Farewell party", "Q1390022"},
	{"Baby shower", "Q797880"},
	{"Meeting", "Q2761147"},
	{"Conference", "Q114834437"},
	{"Telephone call", "Q2296401"},
	{"Video conference", "Q238354"},
	{"Holiday", "Q1445650"},
	{"Public holiday", "Q1197685"},
	{"National day", "Q57598"},
	{"Religious holiday", "Q375011"},
	{"Festival", "Q132241"},
	{"Observance", "Q16675435"},
};
inline constexpr unsigned kEventTypeCount = sizeof(kEventType) / sizeof(kEventType[0]);
/** Common recurrence descriptions offered as suggestions; any custom phrasing is allowed (e.g., every 2 weeks on Monday and Thursday). */
inline constexpr Value kRepeatStyle[] = {
	{"every day", ""},
	{"every weekday", ""},
	{"every week", ""},
	{"every month", ""},
	{"every year", ""},
};
inline constexpr unsigned kRepeatStyleCount = sizeof(kRepeatStyle) / sizeof(kRepeatStyle[0]);
/** Whether an event is confirmed, tentative, or cancelled. */
inline constexpr Value kEventStatus[] = {
	{"Confirmed", ""},
	{"Tentative", ""},
	{"Cancelled", ""},
};
inline constexpr unsigned kEventStatusCount = sizeof(kEventStatus) / sizeof(kEventStatus[0]);
/** How attendees join the event (in person, online, or both). */
inline constexpr Value kAttendanceMode[] = {
	{"Offline", ""},
	{"Online", ""},
	{"Mixed", ""},
};
inline constexpr unsigned kAttendanceModeCount = sizeof(kAttendanceMode) / sizeof(kAttendanceMode[0]);
/** Online meeting services recognized automatically from links. Any other service can be entered manually. */
inline constexpr Value kMeetingType[] = {
	{"Zoom", ""},
	{"Google Meet", ""},
	{"Microsoft Teams", ""},
	{"Webex", ""},
	{"Jitsi", ""},
	{"GoToMeeting", ""},
	{"Whereby", ""},
	{"Skype", ""},
	{"Other", ""},
};
inline constexpr unsigned kMeetingTypeCount = sizeof(kMeetingType) / sizeof(kMeetingType[0]);
/** Attendee's response to an invitation. */
inline constexpr Value kResponseStatus[] = {
	{"Accepted", ""},
	{"Declined", ""},
	{"Tentative", ""},
	{"Needs action", ""},
	{"Delegated", ""},
};
inline constexpr unsigned kResponseStatusCount = sizeof(kResponseStatus) / sizeof(kResponseStatus[0]);
}	// namespace values

namespace mime {
/** Event: Something that happens in time (meeting, trip, task), defined by start/end or start/duration — exact or approximate. */
inline constexpr char kEvent[] = "entity/x-vnd.sen-labs.entity.event";
/** Calendar: A calendar grouping multiple events (such as an export or shared calendar). Single-event files are treated directly as Events. */
inline constexpr char kCalendar[] = "entity/x-vnd.sen-labs.entity.calendar";
/** iCalendar: Calendar file format (iCalendar, vCalendar). */
inline constexpr char kCalendarFile[] = "text/calendar";
/** Between: Ends before the other begins, with a gap in between (Allen's before/after). */
inline constexpr char kTemporalBetween[] = "relation/x-vnd.sen-labs.relation.temporal.between";
/** Meets: Ends right as the other begins, with no gap (Allen's meets/met by). */
inline constexpr char kTemporalMeets[] = "relation/x-vnd.sen-labs.relation.temporal.meets";
/** Overlaps: Starts before and ends during the other — a classic schedule overlap (Allen's overlaps). */
inline constexpr char kTemporalOverlaps[] = "relation/x-vnd.sen-labs.relation.temporal.overlaps";
/** During: Starts after and ends before the other (Allen's during/contains). */
inline constexpr char kTemporalDuring[] = "relation/x-vnd.sen-labs.relation.temporal.during";
/** Equals: Shares the exact same start and end time (Allen's equals). */
inline constexpr char kTemporalEquals[] = "relation/x-vnd.sen-labs.relation.temporal.equals";
/** Events: Events contained in a calendar file (resolved on demand as a self-relation). Opening or linking an event materializes it as its own Event file. */
inline constexpr char kCalendarEvents[] = "relation/x-vnd.sen-labs.relation.calendar.events";
/** Active During: A context that switches on by itself while an event takes place (inversely, the event activates it). */
inline constexpr char kTemporalActiveDuring[] = "relation/x-vnd.sen-labs.relation.temporal.active-during";
/** Attendee: Person invited to or organizing an event, with role (organizer, required, optional, chair, resource) and response status. */
inline constexpr char kEventAttendee[] = "relation/x-vnd.sen-labs.relation.event.attendee";
/** Takes place at: Place where an event takes place (inversely, hosts the event). */
inline constexpr char kEventLocation[] = "relation/x-vnd.sen-labs.relation.event.location";
/** Event Series: Adjacent occurrences of a repeating event, computed from its recurrence rule and exceptions. */
inline constexpr char kEventSeries[] = "relation/x-vnd.sen-labs.relation.event.series";
}	// namespace mime

}	// namespace temporal
}	// namespace onto
}	// namespace sen
