/*
File spaceconstraint.cpp
*/

/***************************************************************************
                          spaceconstraint.cpp  -  description
                             -------------------
    begin                : 2002
    copyright            : (C) 2002 by Liviu Lalescu
    email                : Please see https://lalescu.ro/liviu/ for details about contacting Liviu Lalescu (in particular, you can find there the email address)
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software: you can redistribute it and/or modify  *
 *   it under the terms of the GNU Affero General Public License as        *
 *   published by the Free Software Foundation, version 3 of the License.  *
 *                                                                         *
 ***************************************************************************/

#include "timetable_defs.h"
#include "spaceconstraint.h"
#include "rules.h"
#include "activity.h"
#include "teacher.h"
#include "subject.h"
#include "activitytag.h"
#include "studentsset.h"
#include "room.h"
#include "solution.h"

#include "matrix.h"

#include "generate_pre.h"

#include <QString>
#include <QSet>
#include <QHash>
#include <QPair>

#include <QDataStream>

#include "messageboxes.h"

extern Matrix2D<bool> breakDayHour;

extern Matrix3D<bool> buildingNotAvailableDayHour;

//1
QDataStream& operator<<(QDataStream& stream, const ConstraintBasicCompulsorySpace& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	return stream;
}

//2
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomNotAvailableTimes& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.days<<sc.hours<<sc.room;

	return stream;
}

//3
QDataStream& operator<<(QDataStream& stream, const ConstraintActivityPreferredRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.activityId<<sc.permanentlyLocked<<sc.roomName<<sc.preferredRealRoomsNames;

	return stream;
}

//4
QDataStream& operator<<(QDataStream& stream, const ConstraintActivityPreferredRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.activityId<<sc.roomsNames;

	return stream;
}

//5
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetHomeRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomName<<sc.studentsName;

	return stream;
}

//6
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetHomeRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomsNames<<sc.studentsName;

	return stream;
}

//7
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherHomeRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomName<<sc.teacherName;

	return stream;
}

//8
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherHomeRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomsNames<<sc.teacherName;

	return stream;
}

//9
QDataStream& operator<<(QDataStream& stream, const ConstraintSubjectPreferredRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomName<<sc.subjectName;

	return stream;
}

//10
QDataStream& operator<<(QDataStream& stream, const ConstraintSubjectPreferredRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomsNames<<sc.subjectName;

	return stream;
}

//11
QDataStream& operator<<(QDataStream& stream, const ConstraintSubjectActivityTagPreferredRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomName<<sc.subjectName<<sc.activityTagName;

	return stream;
}

//12
QDataStream& operator<<(QDataStream& stream, const ConstraintSubjectActivityTagPreferredRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomsNames<<sc.subjectName<<sc.activityTagName;

	return stream;
}

//13
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxBuildingChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay;

	return stream;
}

//14
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxBuildingChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.studentsName;

	return stream;
}

//15
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxBuildingChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerWeek;

	return stream;
}

//16
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxBuildingChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerWeek<<sc.studentsName;

	return stream;
}

//17
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMinGapsBetweenBuildingChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenBuildingChanges;

	return stream;
}

//18
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMinGapsBetweenBuildingChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenBuildingChanges<<sc.studentsName;

	return stream;
}

//19
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxBuildingChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay;

	return stream;
}

//20
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxBuildingChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.teacherName;

	return stream;
}

//21
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxBuildingChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerWeek;

	return stream;
}

//22
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxBuildingChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerWeek<<sc.teacherName;

	return stream;
}

//23
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMinGapsBetweenBuildingChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenBuildingChanges;

	return stream;
}

//24
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMinGapsBetweenBuildingChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenBuildingChanges<<sc.teacherName;

	return stream;
}

//25
QDataStream& operator<<(QDataStream& stream, const ConstraintActivityTagPreferredRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomName<<sc.activityTagName;

	return stream;
}

//26
QDataStream& operator<<(QDataStream& stream, const ConstraintActivityTagPreferredRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.roomsNames<<sc.activityTagName;

	return stream;
}

//27
QDataStream& operator<<(QDataStream& stream, const ConstraintActivitiesOccupyMaxDifferentRooms& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.activitiesIds<<sc.maxDifferentRooms;

	return stream;
}

//28
QDataStream& operator<<(QDataStream& stream, const ConstraintActivitiesSameRoomIfConsecutive& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.activitiesIds;

	return stream;
}

//29
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxRoomChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay;

	return stream;
}

//30
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxRoomChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.studentsName;

	return stream;
}

//31
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxRoomChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerWeek;

	return stream;
}

//32
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxRoomChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerWeek<<sc.studentsName;

	return stream;
}

//33
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMinGapsBetweenRoomChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenRoomChanges;

	return stream;
}

//34
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMinGapsBetweenRoomChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenRoomChanges<<sc.studentsName;

	return stream;
}

//35
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxRoomChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay;

	return stream;
}

//36
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxRoomChangesPerDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.teacherName;

	return stream;
}

//37
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxRoomChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerWeek;

	return stream;
}

//38
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxRoomChangesPerWeek& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerWeek<<sc.teacherName;

	return stream;
}

//39
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMinGapsBetweenRoomChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenRoomChanges;

	return stream;
}

//40
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMinGapsBetweenRoomChanges& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minGapsBetweenRoomChanges<<sc.teacherName;

	return stream;
}

//41
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherRoomNotAvailableTimes& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.days<<sc.hours<<sc.teacherName<<sc.room;

	return stream;
}

//42
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxRoomChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay;

	return stream;
}

//43
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxRoomChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.studentsName;

	return stream;
}

//44
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxRoomChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay;

	return stream;
}

//45
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxRoomChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.teacherName;

	return stream;
}

//46
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxBuildingChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay;

	return stream;
}

//47
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxBuildingChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.studentsName;

	return stream;
}

//48
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxBuildingChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay;

	return stream;
}

//49
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxBuildingChangesPerRealDay& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.teacherName;

	return stream;
}

//50
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxBuildingChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//51
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxBuildingChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.studentsName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//52
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxBuildingChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//53
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxBuildingChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.teacherName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//54
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//55
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.studentsName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//56
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//57
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxBuildingChangesPerDay<<sc.teacherName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//58
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxRoomChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//59
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxRoomChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.studentsName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//60
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxRoomChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//61
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxRoomChangesPerDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.teacherName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//62
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//63
QDataStream& operator<<(QDataStream& stream, const ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.studentsName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//64
QDataStream& operator<<(QDataStream& stream, const ConstraintTeachersMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//65
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxRoomChangesPerDay<<sc.teacherName<<sc.intervalStart<<sc.intervalEnd;

	return stream;
}

//66
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomMaxActivityTagsPerDayFromSet& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.room<<sc.maxTags<<sc.tagsList;

	return stream;
}

//67
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomMaxActivityTagsPerRealDayFromSet& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.room<<sc.maxTags<<sc.tagsList;

	return stream;
}

//68
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomMaxActivityTagsPerWeekFromSet& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.room<<sc.maxTags<<sc.tagsList;

	return stream;
}

//69
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomPairOfMutuallyExclusiveTimeSlots& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.room<<sc.day1<<sc.hour1<<sc.day2<<sc.hour2;

	return stream;
}

//70
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.room<<sc.selectedDays1<<sc.selectedHours1<<sc.selectedDays2<<sc.selectedHours2;

	return stream;
}

//71
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.room<<sc.maxOccupiedSets<<sc.selectedDays<<sc.selectedHours;

	return stream;
}

//72
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsMaxActivityTagsPerDayFromSet& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxTags<<sc.tagsList;

	return stream;
}

//73
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsMaxActivityTagsPerRealDayFromSet& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxTags<<sc.tagsList;

	return stream;
}

//74
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsMaxActivityTagsPerWeekFromSet& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxTags<<sc.tagsList;

	return stream;
}

//75
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsPairOfMutuallyExclusiveTimeSlots& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.day1<<sc.hour1<<sc.day2<<sc.hour2;

	return stream;
}

//76
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.selectedDays1<<sc.selectedHours1<<sc.selectedDays2<<sc.selectedHours2;

	return stream;
}

//77
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxOccupiedSets<<sc.selectedDays<<sc.selectedHours;

	return stream;
}

//78
QDataStream& operator<<(QDataStream& stream, const ConstraintBuildingMinActivitiesInEachAvailableTimeSlot& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.building<<sc.minActivities;

	return stream;
}

//79
QDataStream& operator<<(QDataStream& stream, const ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.minActivities;

	return stream;
}

//80
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomMaxActivitiesPerTeacher& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxActivitiesPerTeacher<<sc.keepSameRoomInABuilding<<sc.room;

	return stream;
}

//81
QDataStream& operator<<(QDataStream& stream, const ConstraintRoomsMaxActivitiesPerTeacher& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxActivitiesPerTeacher<<sc.keepSameRoomInABuilding;

	return stream;
}

//82
QDataStream& operator<<(QDataStream& stream, const ConstraintTeacherMaxActivitiesInRoom& sc)
{
	//stream<<sc.type;
	stream<<sc.weightPercentage;
	stream<<sc.active;
	stream<<sc.comments;

	stream<<sc.maxActivitiesInRoom<<sc.keepSameRoomInABuilding<<sc.room<<sc.teacherName;

	return stream;
}

//1
QDataStream& operator>>(QDataStream& stream, ConstraintBasicCompulsorySpace& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	return stream;
}

//2
QDataStream& operator>>(QDataStream& stream, ConstraintRoomNotAvailableTimes& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.days>>sc.hours>>sc.room;

	return stream;
}

//3
QDataStream& operator>>(QDataStream& stream, ConstraintActivityPreferredRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.activityId>>sc.permanentlyLocked>>sc.roomName>>sc.preferredRealRoomsNames;

	return stream;
}

//4
QDataStream& operator>>(QDataStream& stream, ConstraintActivityPreferredRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.activityId>>sc.roomsNames;

	return stream;
}

//5
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetHomeRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomName>>sc.studentsName;

	return stream;
}

//6
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetHomeRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomsNames>>sc.studentsName;

	return stream;
}

//7
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherHomeRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomName>>sc.teacherName;

	return stream;
}

//8
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherHomeRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomsNames>>sc.teacherName;

	return stream;
}

//9
QDataStream& operator>>(QDataStream& stream, ConstraintSubjectPreferredRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomName>>sc.subjectName;

	return stream;
}

//10
QDataStream& operator>>(QDataStream& stream, ConstraintSubjectPreferredRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomsNames>>sc.subjectName;

	return stream;
}

//11
QDataStream& operator>>(QDataStream& stream, ConstraintSubjectActivityTagPreferredRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomName>>sc.subjectName>>sc.activityTagName;

	return stream;
}

//12
QDataStream& operator>>(QDataStream& stream, ConstraintSubjectActivityTagPreferredRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomsNames>>sc.subjectName>>sc.activityTagName;

	return stream;
}

//13
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxBuildingChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay;

	return stream;
}

//14
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxBuildingChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.studentsName;

	return stream;
}

//15
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxBuildingChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerWeek;

	return stream;
}

//16
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxBuildingChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerWeek>>sc.studentsName;

	return stream;
}

//17
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMinGapsBetweenBuildingChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenBuildingChanges;

	return stream;
}

//18
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMinGapsBetweenBuildingChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenBuildingChanges>>sc.studentsName;

	return stream;
}

//19
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxBuildingChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay;

	return stream;
}

//20
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxBuildingChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.teacherName;

	return stream;
}

//21
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxBuildingChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerWeek;

	return stream;
}

//22
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxBuildingChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerWeek>>sc.teacherName;

	return stream;
}

//23
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMinGapsBetweenBuildingChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenBuildingChanges;

	return stream;
}

//24
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMinGapsBetweenBuildingChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenBuildingChanges>>sc.teacherName;

	return stream;
}

//25
QDataStream& operator>>(QDataStream& stream, ConstraintActivityTagPreferredRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomName>>sc.activityTagName;

	return stream;
}

//26
QDataStream& operator>>(QDataStream& stream, ConstraintActivityTagPreferredRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.roomsNames>>sc.activityTagName;

	return stream;
}

//27
QDataStream& operator>>(QDataStream& stream, ConstraintActivitiesOccupyMaxDifferentRooms& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.activitiesIds>>sc.maxDifferentRooms;

	return stream;
}

//28
QDataStream& operator>>(QDataStream& stream, ConstraintActivitiesSameRoomIfConsecutive& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.activitiesIds;

	return stream;
}

//29
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxRoomChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay;

	return stream;
}

//30
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxRoomChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.studentsName;

	return stream;
}

//31
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxRoomChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerWeek;

	return stream;
}

//32
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxRoomChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerWeek>>sc.studentsName;

	return stream;
}

//33
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMinGapsBetweenRoomChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenRoomChanges;

	return stream;
}

//34
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMinGapsBetweenRoomChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenRoomChanges>>sc.studentsName;

	return stream;
}

//35
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxRoomChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay;

	return stream;
}

//36
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxRoomChangesPerDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.teacherName;

	return stream;
}

//37
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxRoomChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerWeek;

	return stream;
}

//38
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxRoomChangesPerWeek& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerWeek>>sc.teacherName;

	return stream;
}

//39
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMinGapsBetweenRoomChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenRoomChanges;

	return stream;
}

//40
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMinGapsBetweenRoomChanges& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minGapsBetweenRoomChanges>>sc.teacherName;

	return stream;
}

//41
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherRoomNotAvailableTimes& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.days>>sc.hours>>sc.teacherName>>sc.room;

	return stream;
}

//42
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxRoomChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay;

	return stream;
}

//43
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxRoomChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.studentsName;

	return stream;
}

//44
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxRoomChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay;

	return stream;
}

//45
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxRoomChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.teacherName;

	return stream;
}

//46
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxBuildingChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay;

	return stream;
}

//47
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxBuildingChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.studentsName;

	return stream;
}

//48
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxBuildingChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay;

	return stream;
}

//49
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxBuildingChangesPerRealDay& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.teacherName;

	return stream;
}

//50
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxBuildingChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//51
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxBuildingChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.studentsName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//52
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxBuildingChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//53
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxBuildingChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.teacherName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//54
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//55
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.studentsName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//56
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//57
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxBuildingChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxBuildingChangesPerDay>>sc.teacherName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//58
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxRoomChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//59
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxRoomChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.studentsName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//60
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxRoomChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//61
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxRoomChangesPerDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.teacherName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//62
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//63
QDataStream& operator>>(QDataStream& stream, ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.studentsName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//64
QDataStream& operator>>(QDataStream& stream, ConstraintTeachersMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//65
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxRoomChangesPerRealDayInInterval& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxRoomChangesPerDay>>sc.teacherName>>sc.intervalStart>>sc.intervalEnd;

	return stream;
}

//66
QDataStream& operator>>(QDataStream& stream, ConstraintRoomMaxActivityTagsPerDayFromSet& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.room>>sc.maxTags>>sc.tagsList;

	return stream;
}

//67
QDataStream& operator>>(QDataStream& stream, ConstraintRoomMaxActivityTagsPerRealDayFromSet& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.room>>sc.maxTags>>sc.tagsList;

	return stream;
}

//68
QDataStream& operator>>(QDataStream& stream, ConstraintRoomMaxActivityTagsPerWeekFromSet& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.room>>sc.maxTags>>sc.tagsList;

	return stream;
}

//69
QDataStream& operator>>(QDataStream& stream, ConstraintRoomPairOfMutuallyExclusiveTimeSlots& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.room>>sc.day1>>sc.hour1>>sc.day2>>sc.hour2;

	return stream;
}

//70
QDataStream& operator>>(QDataStream& stream, ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.room>>sc.selectedDays1>>sc.selectedHours1>>sc.selectedDays2>>sc.selectedHours2;

	return stream;
}

//71
QDataStream& operator>>(QDataStream& stream, ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.room>>sc.maxOccupiedSets>>sc.selectedDays>>sc.selectedHours;

	return stream;
}

//72
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsMaxActivityTagsPerDayFromSet& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxTags>>sc.tagsList;

	return stream;
}

//73
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsMaxActivityTagsPerRealDayFromSet& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxTags>>sc.tagsList;

	return stream;
}

//74
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsMaxActivityTagsPerWeekFromSet& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxTags>>sc.tagsList;

	return stream;
}

//75
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsPairOfMutuallyExclusiveTimeSlots& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.day1>>sc.hour1>>sc.day2>>sc.hour2;

	return stream;
}

//76
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.selectedDays1>>sc.selectedHours1>>sc.selectedDays2>>sc.selectedHours2;

	return stream;
}

//77
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxOccupiedSets>>sc.selectedDays>>sc.selectedHours;

	return stream;
}

//78
QDataStream& operator>>(QDataStream& stream, ConstraintBuildingMinActivitiesInEachAvailableTimeSlot& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.building>>sc.minActivities;

	return stream;
}

//79
QDataStream& operator>>(QDataStream& stream, ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.minActivities;

	return stream;
}

//80
QDataStream& operator>>(QDataStream& stream, ConstraintRoomMaxActivitiesPerTeacher& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxActivitiesPerTeacher>>sc.keepSameRoomInABuilding>>sc.room;

	return stream;
}

//81
QDataStream& operator>>(QDataStream& stream, ConstraintRoomsMaxActivitiesPerTeacher& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxActivitiesPerTeacher>>sc.keepSameRoomInABuilding;

	return stream;
}

//82
QDataStream& operator>>(QDataStream& stream, ConstraintTeacherMaxActivitiesInRoom& sc)
{
	//stream>>sc.type;
	stream>>sc.weightPercentage;
	stream>>sc.active;
	stream>>sc.comments;

	stream>>sc.maxActivitiesInRoom>>sc.keepSameRoomInABuilding>>sc.room>>sc.teacherName;

	return stream;
}

static QString trueFalse(bool x)
{
	if(!x)
		return QString("false");
	else
		return QString("true");
}

static QString yesNoTranslated(bool x)
{
	if(!x)
		return QCoreApplication::translate("SpaceConstraint", "no", "negative");
	else
		return QCoreApplication::translate("SpaceConstraint", "yes", "affirmative");
}

static Matrix3D<int> roomsMatrix;

static int rooms_conflicts=-1;

QString getActivityDescription(Rules& r, int id); //implemented in timeconstraint.cpp
QString getActivityDetailedDescription(Rules& r, int id); //implemented in timeconstraint.cpp

QString listsOfDaysAndHoursToTable(Rules& r, const QList<int>& days, const QList<int>& hours, bool direct, bool notAvailable, bool colors); //implemented in timeconstraint.cpp
QString listsOfListsOfDaysAndHoursToTableOfNumbers(Rules& r, const QList<QList<int>>& days, const QList<QList<int>>& hours, bool colors); //implemented in timeconstraint.cpp

void populateInternalSubgroupsList(const Rules& r, const StudentsSet* ss, QList<int>& iSubgroupsList); //implemented in timeconstraint.cpp

bool spaceConstraintCanHaveAnyWeight(int type)
{
	assert(type!=CONSTRAINT_GENERIC_SPACE);

	assert(type!=CONSTRAINT_ACTIVITY_PREFERRED_ROOM);
	/*if(type==CONSTRAINT_ACTIVITY_PREFERRED_ROOM){
		if(((ConstraintActivityPreferredRoom*)this)->preferredRealRoomsNames.isEmpty())
			return true;
		else
			return false;
	}*/
	
	bool t;

	switch(type){
		case CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES:
			t=true;
			break;
		
		default:
			t=false;
			break;
	}
	
	return t;
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

SpaceConstraint::SpaceConstraint()
{
	type=CONSTRAINT_GENERIC_SPACE;
	
	active=true;
	comments=QString("");
}

SpaceConstraint::~SpaceConstraint()
{
}

SpaceConstraint::SpaceConstraint(double wp)
{
	type=CONSTRAINT_GENERIC_SPACE;

	weightPercentage=wp;
	assert(wp<=100 && wp>=0);

	active=true;
	comments=QString("");
}

bool SpaceConstraint::canHaveAnyWeight()
{
	if(type==CONSTRAINT_ACTIVITY_PREFERRED_ROOM){
		if(((ConstraintActivityPreferredRoom*)this)->preferredRealRoomsNames.isEmpty())
			return true;
		else
			return false;
	}

	return spaceConstraintCanHaveAnyWeight(type);
}

bool SpaceConstraint::canBeUsedInOfficialMode()
{
	assert(type!=CONSTRAINT_GENERIC_SPACE);

	bool t;
	
	switch(type){
		case CONSTRAINT_BASIC_COMPULSORY_SPACE:
			[[fallthrough]];
		case CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_OCCUPY_MAX_DIFFERENT_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_SAME_ROOM_IF_CONSECUTIVE:
			[[fallthrough]];
		//2019-11-14
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_OCCUPIES_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_OCCUPY_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_BUILDING_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_BUILDINGS_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ACTIVITIES_IN_ROOM:
			t=true;
			break;
		
		default:
			t=false;
			break;
	}

	return t;
}

bool SpaceConstraint::canBeUsedInMorningsAfternoonsMode()
{
	assert(type!=CONSTRAINT_GENERIC_SPACE);
	
	bool t;
	
	switch(type){
		case CONSTRAINT_BASIC_COMPULSORY_SPACE:
			[[fallthrough]];
		case CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_OCCUPY_MAX_DIFFERENT_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_SAME_ROOM_IF_CONSECUTIVE:
			[[fallthrough]];
		 //2019-11-14
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		//mornings-afternoons
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_REAL_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_REAL_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_OCCUPIES_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_REAL_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_OCCUPY_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_BUILDING_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_BUILDINGS_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ACTIVITIES_IN_ROOM:
			t=true;
			break;
		
		default:
			t=false;
			break;
	}

	return t;
}

bool SpaceConstraint::canBeUsedInBlockPlanningMode()
{
	assert(type!=CONSTRAINT_GENERIC_SPACE);
	
	bool t;
	
	switch(type){
		case CONSTRAINT_BASIC_COMPULSORY_SPACE:
			[[fallthrough]];
		case CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_OCCUPY_MAX_DIFFERENT_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_SAME_ROOM_IF_CONSECUTIVE:
			[[fallthrough]];
		//2019-11-14
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_OCCUPIES_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_OCCUPY_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_BUILDING_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_BUILDINGS_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ACTIVITIES_IN_ROOM:
			t=true;
			break;
		
		default:
			t=false;
			break;
	}

	return t;
}

bool SpaceConstraint::canBeUsedInTermsMode()
{
	assert(type!=CONSTRAINT_GENERIC_SPACE);
	
	bool t;
	
	switch(type){
		case CONSTRAINT_BASIC_COMPULSORY_SPACE:
			[[fallthrough]];
		case CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOM:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_HOME_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_BUILDING_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_OCCUPY_MAX_DIFFERENT_ROOMS:
			[[fallthrough]];
		case CONSTRAINT_ACTIVITIES_SAME_ROOM_IF_CONSECUTIVE:
			[[fallthrough]];
		//2019-11-14
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_WEEK:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_ROOM_CHANGES:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOM_OCCUPIES_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_OCCUPY_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION:
			[[fallthrough]];
		case CONSTRAINT_BUILDING_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_BUILDINGS_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT:
			[[fallthrough]];
		case CONSTRAINT_ROOM_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_ROOMS_MAX_ACTIVITIES_PER_TEACHER:
			[[fallthrough]];
		case CONSTRAINT_TEACHER_MAX_ACTIVITIES_IN_ROOM:
			t=true;
			break;
		
		default:
			t=false;
			break;
	}

	return t;
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

ConstraintBasicCompulsorySpace::ConstraintBasicCompulsorySpace()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_BASIC_COMPULSORY_SPACE;
	this->weightPercentage=100;
}

ConstraintBasicCompulsorySpace::ConstraintBasicCompulsorySpace(double wp)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_BASIC_COMPULSORY_SPACE;
}

bool ConstraintBasicCompulsorySpace::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
	
	return true;
}

bool ConstraintBasicCompulsorySpace::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintBasicCompulsorySpace::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s = IL2+"<ConstraintBasicCompulsorySpace>\n";
	assert(this->weightPercentage==100.0);
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintBasicCompulsorySpace>\n";
	return s;
}

QString ConstraintBasicCompulsorySpace::getDescription(Rules& r)
{
	Q_UNUSED(r);
	
	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s = tr("Basic compulsory constraints (space)");
	s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));
	
	return begin+s+end;
}

QString ConstraintBasicCompulsorySpace::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("These are the basic compulsory constraints (referring to rooms allocation) for any timetable");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("The basic space constraints try to avoid:");s+="\n";
	s+=QString("- "); s+=tr("rooms assigned to more than one activity simultaneously"); s+="\n";
	s+=QString("- "); s+=tr("activities with more students than the capacity of the room"); s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintBasicCompulsorySpace::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{

	assert(r.internalStructureComputed);

	int roomsConflicts;

	//This constraint fitness calculation routine is called firstly,
	//so we can compute the rooms conflicts faster this way.
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = roomsConflicts = c.getRoomsMatrix(r, roomsMatrix);
		
		c.changedForMatrixCalculationRooms=false;
	}
	else{
		assert(rooms_conflicts>=0);
		roomsConflicts=rooms_conflicts;
	}

	int i;

	qint64 unallocated; //unallocated activities
	int nre; //number of room exhaustions
	int nor; //number of overwhelmed rooms

	//part without logging....................................................................
	if(conflictsString==nullptr){
		//Unallocated activities
		unallocated=0;
		nor=0;
		for(i=0; i<r.nInternalActivities; i++)
			if(c.rooms[i]==UNALLOCATED_SPACE){
				//Firstly, we consider a big clash each unallocated activity.
				//Needs to be very a large constant, bigger than any other broken constraint.
				unallocated += /*r.internalActivitiesList[i].duration * r.internalActivitiesList[i].nSubgroups * */ 10000;
				//(an unallocated activity for a year is more important than an unallocated activity for a subgroup)
			}
			else if(c.rooms[i]!=UNSPECIFIED_ROOM){
				//The capacity of each room must be respected
				//(the number of students must be less than the capacity)
				int rm=c.rooms[i];
				if(r.internalActivitiesList[i].nTotalStudents>r.internalRoomsList[rm]->capacity){
					int tmp;
					//if(r.internalActivitiesList[i].parity==PARITY_WEEKLY)
					//	tmp=2;
					//else
						tmp=1;
	
					nor+=tmp;
				}
			}

		//Calculates the number of rooms exhaustion (when a room is occupied
		//for more than one activity at the same time)
		/*nre=0;
		for(i=0; i<r.nInternalRooms; i++)
			for(int j=0; j<r.nDaysPerWeek; j++)
				for(int k=0; k<r.nHoursPerDay; k++){
					int tmp=roomsMatrix[i][j][k]-1;
					if(tmp>0){
						if(conflictsString!=nullptr){
							QString s=tr("Space constraint basic compulsory: room with name %1 has more than one allocated activity on day %2, hour %3.")
								.arg(r.internalRoomsList[i]->name)
								.arg(r.daysOfTheWeek[j])
								.arg(r.hoursOfTheDay[k]);
							s+=" ";
							s+=tr("This increases the conflicts total by %1").arg(tmp*weightPercentage/100);
						
							dl.append(s);
							cl.append(tmp*weightPercentage/100);
						
							*conflictsString += s+"\n";
						}
						nre+=tmp;
					}
				}
		*/
		nre=roomsConflicts;
	}
	//part with logging....................................................................
	else{
		//Unallocated activities
		unallocated=0;
		nor=0;
		for(i=0; i<r.nInternalActivities; i++)
			if(c.rooms[i]==UNALLOCATED_SPACE){
				//Firstly, we consider a big clash each unallocated activity.
				//Needs to be very a large constant, bigger than any other broken constraint.
				unallocated += /*r.internalActivitiesList[i].duration * r.internalActivitiesList[i].nSubgroups * */ 10000;
				//(an unallocated activity for a year is more important than an unallocated activity for a subgroup)
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint basic compulsory broken: unallocated activity with id=%1 (%2)",
						"%2 is the detailed description of the activity").arg(r.internalActivitiesList[i].id).arg(getActivityDetailedDescription(r, r.internalActivitiesList[i].id));
					s+=QString(" - ");
					s+=tr("this increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*10000));
					
					dl.append(s);
					cl.append(weightPercentage/100 * 10000);
					
					*conflictsString+=s+"\n";

					/*(*conflictsString) += tr("Space constraint basic compulsory: unallocated activity with id=%1").arg(r.internalActivitiesList[i].id);
					(*conflictsString) += tr(" - this increases the conflicts total by %1")
						.arg(weight*10000);
					(*conflictsString) += "\n";*/
				}
			}
			else if(c.rooms[i]!=UNSPECIFIED_ROOM){
				//The capacity of each room must be respected
				//(the number of students must be less than the capacity)
				int rm=c.rooms[i];
				if(r.internalActivitiesList[i].nTotalStudents>r.internalRoomsList[rm]->capacity){
					int tmp;
					//if(r.internalActivitiesList[i].parity==PARITY_WEEKLY)
					//	tmp=2;
					//else
						tmp=1;
	
					nor+=tmp;

					if(conflictsString!=nullptr){
						QString s;
						s=tr("Space constraint basic compulsory: room %1 has allocated activity with id %2 (%3) and the capacity of the room is overloaded",
							"%2 is act id, %3 is detailed description of activity")
						.arg(r.internalRoomsList[rm]->name)
						.arg(r.internalActivitiesList[i].id)
						.arg(getActivityDetailedDescription(r, r.internalActivitiesList[i].id));
						s+=". ";
						s+=tr("This increases conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100));
						
						dl.append(s);
						cl.append(weightPercentage/100);
						
						*conflictsString += s+"\n";
					}
				}
			}

		//Calculates the number of rooms exhaustion (when a room is occupied
		//for more than one activity at the same time)
		nre=roomsConflicts;
		/*nre=0;
		for(i=0; i<r.nInternalRooms; i++){
			if(r.internalRoomsList[i]->isVirtual==false){
				for(int j=0; j<r.nDaysPerWeek; j++)
					for(int k=0; k<r.nHoursPerDay; k++){
						int tmp=roomsMatrix[i][j][k]-1;
						if(tmp>0){
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint basic compulsory: room with name %1 has more than one allocated activity on day %2, hour %3.")
									.arg(r.internalRoomsList[i]->name)
									.arg(r.daysOfTheWeek[j])
									.arg(r.hoursOfTheDay[k]);
								s+=" ";
								s+=tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(tmp*weightPercentage/100));
							
								dl.append(s);
								cl.append(tmp*weightPercentage/100);
							
								*conflictsString += s+"\n";
							}
							nre+=tmp;
						}
					}
			}
		}*/
	}
		
	if(this->weightPercentage==100){
		//assert(unallocated==0);
		assert(nre==0);
		assert(nor==0);
	}

	return weightPercentage/100 * (unallocated + qint64(nre) + qint64(nor)); //fitness factor
}

bool ConstraintBasicCompulsorySpace::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintBasicCompulsorySpace::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintBasicCompulsorySpace::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintBasicCompulsorySpace::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintBasicCompulsorySpace::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintBasicCompulsorySpace::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintBasicCompulsorySpace::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintBasicCompulsorySpace::categoryOfSpaceConstraint()
{
	return IS_BASIC_SPACE_CONSTRAINT;
}

bool ConstraintBasicCompulsorySpace::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintBasicCompulsorySpace::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintBasicCompulsorySpace::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintBasicCompulsorySpace::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomNotAvailableTimes::ConstraintRoomNotAvailableTimes()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES;
}

ConstraintRoomNotAvailableTimes::ConstraintRoomNotAvailableTimes(double wp, const QString& rn, const QList<int>& d, const QList<int>& h)
	: SpaceConstraint(wp)
{
	this->room=rn;
	this->days=d;
	this->hours=h;
	this->type=CONSTRAINT_ROOM_NOT_AVAILABLE_TIMES;
}

bool ConstraintRoomNotAvailableTimes::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintRoomNotAvailableTimes::getXmlDescription(Rules& r)
{
	QString s=IL2+"<ConstraintRoomNotAvailableTimes>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Number_of_Not_Available_Times>"+QString::number(this->days.count())+"</Number_of_Not_Available_Times>\n";
	assert(days.count()==hours.count());
	for(int i=0; i<days.count(); i++){
		s+=IL3+"<Not_Available_Time>\n";
		if(this->days.at(i)>=0)
			s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->days.at(i)])+"</Day>\n";
		if(this->hours.at(i)>=0)
			s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->hours.at(i)])+"</Hour>\n";
		s+=IL3+"</Not_Available_Time>\n";
	}

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomNotAvailableTimes>\n";
	return s;
}

QString ConstraintRoomNotAvailableTimes::getDescription(Rules& r)
{
	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Room not available");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	s+=tr("NA at:", "Not available at");
	s+=" ";
	assert(days.count()==hours.count());
	for(int i=0; i<days.count(); i++){
		if(this->days.at(i)>=0){
			s+=r.daysOfTheWeek[this->days.at(i)];
			s+=" ";
		}
		if(this->hours.at(i)>=0){
			s+=r.hoursOfTheDay[this->hours.at(i)];
		}
		if(i<days.count()-1)
			s+=translatedSemicolonSpace();
	}

	return begin+s+end;
}

QString ConstraintRoomNotAvailableTimes::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(showTeacherDetails);

	if(!richText){
		QString s=tr("Space constraint");s+="\n";
		s+=tr("Room not available");s+="\n";
		s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
		s+=tr("Room=%1").arg(this->room);s+="\n";

		s+=tr("Not available at:", "It refers to a room");
		s+="\n";
		assert(days.count()==hours.count());
		for(int i=0; i<days.count(); i++){
			if(this->days.at(i)>=0){
				s+=r.daysOfTheWeek[this->days.at(i)];
				s+=" ";
			}
			if(this->hours.at(i)>=0){
				s+=r.hoursOfTheDay[this->hours.at(i)];
			}
			if(i<days.count()-1)
				s+=translatedSemicolonSpace();
		}
		s+="\n";

		if(!active){
			s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s+="\n";
		}
		if(!comments.isEmpty()){
			s+=tr("Comments=%1").arg(comments);
			s+="\n";
		}

		return s;
	}
	else{
		QString begin=tr("Space constraint");begin+="\n";
		begin+=tr("Room not available");begin+="\n";
		begin+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));begin+="\n";
		begin+=tr("Room=%1").arg(this->room);begin+="\n";

		begin+=tr("Not available at:", "It refers to a room");
		begin+="\n";
		//the first Boolean is 'direct', the second Boolean is 'not available/selected', the third Boolean is 'color'.
		QString middle=listsOfDaysAndHoursToTable(r, days, hours, true, true, colors);
		QString end;
		end+="\n";

		if(!active){
			end+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			end+="\n";
		}
		if(!comments.isEmpty()){
			end+=tr("Comments=%1").arg(comments);
			end+="\n";
		}

		return protect4(begin)+middle+protect4(end);
	}
}

bool ConstraintRoomNotAvailableTimes::computeInternalStructure(QWidget* parent, Rules& r){
	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room not available times is wrong because it refers to nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	assert(days.count()==hours.count());
	for(int k=0; k<days.count(); k++){
		if(this->days.at(k) >= r.nDaysPerWeek){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET information"),
			 tr("Constraint room not available times is wrong because it refers to removed day. Please correct"
			 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
			return false;
		}
		if(this->hours.at(k) >= r.nHoursPerDay){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET information"),
			 tr("Constraint room not available times is wrong because an hour is too late (after the last acceptable slot). Please correct"
			 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
			return false;
		}
	}
	
	assert(this->room_ID>=0);
	
	return true;
}

double ConstraintRoomNotAvailableTimes::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of hours when the room is supposed to be occupied,
	//but it is not available
	//This function considers all the hours, I mean if there are for example 5 weekly courses
	//scheduled on that hour (which is already a broken compulsory constraint - we only
	//are allowed 1 weekly activity for a certain room at a certain hour) we calculate
	//5 broken constraints for that function.
	//TODO: decide if it is better to consider only 2 or 10 as a return value in this particular case
	//(currently it is 10)
	int rm=this->room_ID;

	int nbroken;

	nbroken=0;

	assert(days.count()==hours.count());
	for(int k=0; k<days.count(); k++){
		int d=days.at(k);
		int h=hours.at(k);
		
		if(roomsMatrix[rm][d][h]>0){
			nbroken+=roomsMatrix[rm][d][h];
	
			if(conflictsString!=nullptr){
				QString s= tr("Space constraint room not available times broken for room: %1, on day %2, hour %3")
				 .arg(r.internalRoomsList[rm]->name)
				 .arg(r.daysOfTheWeek[d])
				 .arg(r.hoursOfTheDay[h]);
				s += ". ";
				s += tr("This increases the conflicts total by %1")
				 .arg(CustomFETString::numberPlusTwoDigitsPrecision(roomsMatrix[rm][d][h]*weightPercentage/100));
				
				dl.append(s);
				cl.append(roomsMatrix[rm][d][h]*weightPercentage/100);
			
				*conflictsString += s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomNotAvailableTimes::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomNotAvailableTimes::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomNotAvailableTimes::hasWrongDayOrHour(Rules& r)
{
	assert(days.count()==hours.count());
	
	for(int i=0; i<days.count(); i++)
		if(days.at(i)<0 || days.at(i)>=r.nDaysPerWeek
		 || hours.at(i)<0 || hours.at(i)>=r.nHoursPerDay)
			return true;

	return false;
}

bool ConstraintRoomNotAvailableTimes::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomNotAvailableTimes::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(days.count()==hours.count());
	
	QList<int> newDays;
	QList<int> newHours;
	
	for(int i=0; i<days.count(); i++)
		if(days.at(i)>=0 && days.at(i)<r.nDaysPerWeek
		 && hours.at(i)>=0 && hours.at(i)<r.nHoursPerDay){
			newDays.append(days.at(i));
			newHours.append(hours.at(i));
		}
	
	days=newDays;
	hours=newHours;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomNotAvailableTimes::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	assert(days.count()==hours.count());
	
	QList<int> newDays;
	QList<int> newHours;
	
	for(int i=0; i<days.count(); i++)
		if(newExistingDaysHash.contains(days.at(i))){
			newDays.append(newExistingDaysHash.value(days.at(i)));
			newHours.append(hours.at(i));
		}
	
	days=newDays;
	hours=newHours;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherRoomNotAvailableTimes::ConstraintTeacherRoomNotAvailableTimes()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES;
}

ConstraintTeacherRoomNotAvailableTimes::ConstraintTeacherRoomNotAvailableTimes(double wp, const QString& tn, const QString& rn, const QList<int>& d, const QList<int>& h)
	: SpaceConstraint(wp)
{
	this->teacherName=tn;
	this->room=rn;
	this->days=d;
	this->hours=h;
	this->type=CONSTRAINT_TEACHER_ROOM_NOT_AVAILABLE_TIMES;
}

bool ConstraintTeacherRoomNotAvailableTimes::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherRoomNotAvailableTimes::getXmlDescription(Rules& r){
	QString s=IL2+"<ConstraintTeacherRoomNotAvailableTimes>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Number_of_Not_Available_Times>"+QString::number(this->days.count())+"</Number_of_Not_Available_Times>\n";
	assert(days.count()==hours.count());
	for(int i=0; i<days.count(); i++){
		s+=IL3+"<Not_Available_Time>\n";
		if(this->days.at(i)>=0)
			s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->days.at(i)])+"</Day>\n";
		if(this->hours.at(i)>=0)
			s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->hours.at(i)])+"</Hour>\n";
		s+=IL3+"</Not_Available_Time>\n";
	}

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherRoomNotAvailableTimes>\n";
	return s;
}

QString ConstraintTeacherRoomNotAvailableTimes::getDescription(Rules& r){
	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher room not available");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("T:%1", "Teacher").arg(this->teacherName);s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	s+=tr("NA at:", "Not available at");
	s+=" ";
	assert(days.count()==hours.count());
	for(int i=0; i<days.count(); i++){
		if(this->days.at(i)>=0){
			s+=r.daysOfTheWeek[this->days.at(i)];
			s+=" ";
		}
		if(this->hours.at(i)>=0){
			s+=r.hoursOfTheDay[this->hours.at(i)];
		}
		if(i<days.count()-1)
			s+=translatedSemicolonSpace();
	}

	return begin+s+end;
}

QString ConstraintTeacherRoomNotAvailableTimes::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(showTeacherDetails);

	if(!richText){
		QString s=tr("Space constraint");s+="\n";
		s+=tr("Teacher room not available");s+="\n";
		s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
		s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";
		s+=tr("Room=%1").arg(this->room);s+="\n";

		s+=tr("Not available at:", "It refers to a room");
		s+="\n";
		assert(days.count()==hours.count());
		for(int i=0; i<days.count(); i++){
			if(this->days.at(i)>=0){
				s+=r.daysOfTheWeek[this->days.at(i)];
				s+=" ";
			}
			if(this->hours.at(i)>=0){
				s+=r.hoursOfTheDay[this->hours.at(i)];
			}
			if(i<days.count()-1)
				s+=translatedSemicolonSpace();
		}
		s+="\n";

		if(!active){
			s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s+="\n";
		}
		if(!comments.isEmpty()){
			s+=tr("Comments=%1").arg(comments);
			s+="\n";
		}

		return s;
	}
	else{
		QString begin=tr("Space constraint");begin+="\n";
		begin+=tr("Teacher room not available");begin+="\n";
		begin+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));begin+="\n";
		begin+=tr("Teacher=%1").arg(this->teacherName);begin+="\n";
		begin+=tr("Room=%1").arg(this->room);begin+="\n";

		begin+=tr("Not available at:", "It refers to a room");
		begin+="\n";
		//the first Boolean is 'direct', the second Boolean is 'not available/selected', the third Boolean is 'color'.
		QString middle=listsOfDaysAndHoursToTable(r, days, hours, true, true, colors);
		QString end;
		end+="\n";

		if(!active){
			end+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			end+="\n";
		}
		if(!comments.isEmpty()){
			end+=tr("Comments=%1").arg(comments);
			end+="\n";
		}

		return protect4(begin)+middle+protect4(end);
	}
}

bool ConstraintTeacherRoomNotAvailableTimes::computeInternalStructure(QWidget* parent, Rules& r){
	teacher_ID=r.teachersHash.value(teacherName, -1);
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher room not available times is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		 
		return false;
	}

	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher room not available times is wrong because it refers to nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		 
		return false;
	}	

	assert(days.count()==hours.count());
	for(int k=0; k<days.count(); k++){
		if(this->days.at(k) >= r.nDaysPerWeek){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET information"),
			 tr("Constraint teacher room not available times is wrong because it refers to removed day. Please correct"
			 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		 
			return false;
		}		
		if(this->hours.at(k) >= r.nHoursPerDay){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET information"),
			 tr("Constraint teacher room not available times is wrong because an hour is too late (after the last acceptable slot). Please correct"
			 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		 
			return false;
		}
	}
	
	assert(this->teacher_ID>=0);
	assert(this->room_ID>=0);
	
	return true;
}

double ConstraintTeacherRoomNotAvailableTimes::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrices roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of hours when the teacher+room is supposed to be occupied,
	//but it is not available
	//This function consideres all the hours, I mean if there are for example 5 weekly courses
	//scheduled on that hour (which is already a broken compulsory constraint - we only
	//are allowed 1 weekly activity for a certain room at a certain hour) we calculate
	//5 broken constraints for that function.
	//TODO: decide if it is better to consider only 2 or 10 as a return value in this particular case
	//(currently it is 10)

	int nbroken=0;

	Teacher* tchpointer=r.internalTeachersList[teacher_ID];
	Matrix2D<QSet<int>> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2].clear();

	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME && c.rooms[ai]!=UNALLOCATED_SPACE && c.rooms[ai]!=UNSPECIFIED_ROOM){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;

			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(!crtRoomsTimetable[d2][h2+dur].contains(c.rooms[ai]));
				assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
				crtRoomsTimetable[d2][h2+dur].insert(c.rooms[ai]);

				Room* vr=r.internalRoomsList[c.rooms[ai]];
				if(vr->isVirtual){
					for(int rr : std::as_const(c.realRoomsList[ai])){
						assert(!crtRoomsTimetable[d2][h2+dur].contains(rr));
						assert(rr>=0 && rr<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur].insert(rr);
					}
				}
			}
		}

	assert(days.count()==hours.count());
	for(int k=0; k<days.count(); k++){
		int d=days.at(k);
		int h=hours.at(k);

		if(crtRoomsTimetable[d][h].contains(room_ID)){
			nbroken++;

			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher room not available times broken for teacher: %1, room: %2, on day %3, hour %4")
				 .arg(r.internalTeachersList[teacher_ID]->name)
				 .arg(r.internalRoomsList[room_ID]->name)
				 .arg(r.daysOfTheWeek[d])
				 .arg(r.hoursOfTheDay[h]);
				s += ". ";
				s += tr("This increases the conflicts total by %1")
				 .arg(CustomFETString::numberPlusTwoDigitsPrecision(1*weightPercentage/100));

				dl.append(s);
				cl.append(1*weightPercentage/100);

				*conflictsString += s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintTeacherRoomNotAvailableTimes::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherRoomNotAvailableTimes::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintTeacherRoomNotAvailableTimes::hasWrongDayOrHour(Rules& r)
{
	assert(days.count()==hours.count());
	
	for(int i=0; i<days.count(); i++)
		if(days.at(i)<0 || days.at(i)>=r.nDaysPerWeek
		 || hours.at(i)<0 || hours.at(i)>=r.nHoursPerDay)
			return true;

	return false;
}

bool ConstraintTeacherRoomNotAvailableTimes::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherRoomNotAvailableTimes::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(days.count()==hours.count());
	
	QList<int> newDays;
	QList<int> newHours;
	
	for(int i=0; i<days.count(); i++)
		if(days.at(i)>=0 && days.at(i)<r.nDaysPerWeek
		 && hours.at(i)>=0 && hours.at(i)<r.nHoursPerDay){
			newDays.append(days.at(i));
			newHours.append(hours.at(i));
		}
	
	days=newDays;
	hours=newHours;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintTeacherRoomNotAvailableTimes::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	assert(days.count()==hours.count());
	
	QList<int> newDays;
	QList<int> newHours;
	
	for(int i=0; i<days.count(); i++)
		if(newExistingDaysHash.contains(days.at(i))){
			newDays.append(newExistingDaysHash.value(days.at(i)));
			newHours.append(hours.at(i));
		}
	
	days=newDays;
	hours=newHours;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintActivityPreferredRoom::ConstraintActivityPreferredRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ACTIVITY_PREFERRED_ROOM;
}

ConstraintActivityPreferredRoom::ConstraintActivityPreferredRoom(double wp, int aid, const QString& room, const QStringList& realRooms, bool perm)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ACTIVITY_PREFERRED_ROOM;
	this->activityId=aid;
	this->roomName=room;
	this->preferredRealRoomsNames=realRooms;
	this->permanentlyLocked=perm;
}

bool ConstraintActivityPreferredRoom::operator==(ConstraintActivityPreferredRoom& c){
	if(this->roomName!=c.roomName)
		return false;
	if(QSet<QString>(this->preferredRealRoomsNames.constBegin(), this->preferredRealRoomsNames.constEnd()) !=
	 QSet<QString>(c.preferredRealRoomsNames.constBegin(), c.preferredRealRoomsNames.constEnd()))
		return false;
	if(this->activityId!=c.activityId)
		return false;
	if(this->weightPercentage!=c.weightPercentage)
		return false;
	if(this->active!=c.active)
		return false;
	//no need to care about permanently locked
	return true;
}

bool ConstraintActivityPreferredRoom::computeInternalStructure(QWidget* parent, Rules& r)
{
	this->_activity=-1;
	int ac=r.activitiesHash.value(activityId, -1);
	assert(ac>=0);
	_activity=ac;
	/*for(ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].id==this->activityId){
			assert(this->_activity==-1);
			this->_activity=ac;
			break;
		}
	if(ac==r.nInternalActivities){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}*/
		
	//this->_room = r.searchRoom(this->roomName);
	_room=r.roomsHash.value(roomName, -1);
	//assert(_room>=0);

	if(this->_room<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong (because preferred room %1 does not exist):\n%2").arg(roomName).arg(this->getDetailedDescription(r)));
		return false;
	}

	assert(this->_room>=0);
	
	preferredRealRooms.clear();
	for(const QString& rrn : std::as_const(preferredRealRoomsNames)){
		int rr=r.roomsHash.value(rrn, -1);

		if(rr<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong (because preferred real room %1 does not exist):\n%2").arg(rrn).arg(this->getDetailedDescription(r)));
			return false;
		}
		
		assert(rr>=0);
		
		preferredRealRooms.insert(rr);
	}
	
	return true;
}

bool ConstraintActivityPreferredRoom::hasInactiveActivities(Rules& r)
{
	if(r.inactiveActivities.contains(this->activityId))
		return true;

	return false;
}

QString ConstraintActivityPreferredRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintActivityPreferredRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Activity_Id>"+CustomFETString::number(this->activityId)+"</Activity_Id>\n";
	s+=IL3+"<Room>"+protect(this->roomName)+"</Room>\n";

	if(!preferredRealRoomsNames.isEmpty()){
		s+=IL3+"<Number_of_Real_Rooms>"+QString::number(preferredRealRoomsNames.count())+"</Number_of_Real_Rooms>\n";
		for(const QString& rrn : std::as_const(preferredRealRoomsNames))
			s+=IL3+"<Real_Room>"+protect(rrn)+"</Real_Room>\n";
	}
	
	s+=IL3+"<Permanently_Locked>";s+=trueFalse(this->permanentlyLocked);s+="</Permanently_Locked>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintActivityPreferredRoom>\n";

	return s;
}

QString ConstraintActivityPreferredRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Activity preferred room"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("Id:%1 (%2)", "%1 is activity id, %2 is detailed description of activity")
		.arg(getActivityDescription(r, this->activityId))
		.arg(getActivityDetailedDescription(r, this->activityId));
	s+=translatedCommaSpace();

	s+=tr("R:%1", "Room").arg(this->roomName);

	if(!preferredRealRoomsNames.isEmpty()){
		s+=" (";
		QStringList sl;
		for(const QString& rrn : std::as_const(preferredRealRoomsNames))
			sl.append(tr("RR:%1", "Real room").arg(rrn));
		s+=sl.join(translatedCommaSpace());
		s+=")";
	}
	
	s+=translatedCommaSpace();
	s+=tr("PL:%1", "Abbreviation for permanently locked").arg(yesNoTranslated(this->permanentlyLocked));

	return begin+s+end;
}

QString ConstraintActivityPreferredRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Activity preferred room"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	
	s+=tr("Activity id=%1 (%2)", "%1 is activity id, %2 is detailed description of activity")
		.arg(getActivityDescription(r, this->activityId))
		.arg(getActivityDetailedDescription(r, this->activityId));
	s+="\n";
	
	s+=tr("Room=%1").arg(this->roomName);s+="\n";

	if(!preferredRealRoomsNames.isEmpty())
		for(const QString& rrn : std::as_const(preferredRealRoomsNames)){
			s+=tr("Real room=%1").arg(rrn);
			s+="\n";
		}
	
	if(this->permanentlyLocked){
		s+=tr("This activity is permanently locked, which means you cannot unlock it from the 'Timetable' menu"
		" (you can unlock this activity by removing the constraint from the constraints dialog or by setting the 'permanently"
		" locked' attribute false when editing this constraint)");
	}
	else{
		s+=tr("This activity is not permanently locked, which means you can unlock it from the 'Timetable' menu");
	}
	s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintActivityPreferredRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts

	int nbroken;
	
	bool ok=true;

	nbroken=0;

	int rm=c.rooms[this->_activity];
	if(/*rm!=UNALLOCATED_SPACE &&*/ rm!=this->_room){
		if(rm!=UNALLOCATED_SPACE){
			ok=false;

			if(conflictsString!=nullptr){
				QString s=tr("Space constraint activity preferred room broken for activity with id=%1 (%2), room=%3",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(this->activityId)
					.arg(getActivityDetailedDescription(r, this->activityId))
					.arg(this->roomName);
					s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
		
				dl.append(s);
				cl.append(1*weightPercentage/100);
			
				*conflictsString += s+"\n";
			}
			nbroken++;
		}
	}
	
	if(rm!=UNALLOCATED_SPACE){
		if(!preferredRealRooms.isEmpty()){
			assert(this->weightPercentage==100.0);
		
			if(preferredRealRooms!=QSet<int>(c.realRoomsList[this->_activity].constBegin(), c.realRoomsList[this->_activity].constEnd())){
				ok=false;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint activity preferred room broken for activity with id=%1 (%2), room=%3, the preferred real rooms are not satisfied",
						"%1 is activity id, %2 is detailed description of activity")
						.arg(this->activityId)
						.arg(getActivityDetailedDescription(r, this->activityId))
						.arg(this->roomName);
						s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
			
					dl.append(s);
					cl.append(1*weightPercentage/100);
			
					*conflictsString += s+"\n";
				}
				nbroken++;
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok);

	return weightPercentage/100 * nbroken;
}

bool ConstraintActivityPreferredRoom::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);

	if(this->activityId==aid)
		return true;
	return false;
}

bool ConstraintActivityPreferredRoom::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintActivityPreferredRoom::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityPreferredRoom::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityPreferredRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityPreferredRoom::isRelatedToRoom(const QString& r)
{
	if(r==this->roomName)
		return true;
	
	if(preferredRealRoomsNames.contains(r))
		return true;
	
	return false;
}

bool ConstraintActivityPreferredRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintActivityPreferredRoom::categoryOfSpaceConstraint()
{
	return IS_ACTIVITY_SPACE_CONSTRAINT;
}

bool ConstraintActivityPreferredRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintActivityPreferredRoom::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintActivityPreferredRoom::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintActivityPreferredRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintActivityPreferredRooms::ConstraintActivityPreferredRooms()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ACTIVITY_PREFERRED_ROOMS;
}

ConstraintActivityPreferredRooms::ConstraintActivityPreferredRooms(double wp, int aid, const QStringList& roomsList)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ACTIVITY_PREFERRED_ROOMS;
	this->activityId=aid;
	this->roomsNames=roomsList;
}

bool ConstraintActivityPreferredRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	_activity=r.activitiesHash.value(activityId, r.nInternalActivities);
	int ac=_activity;

	/*this->_activity=-1;
	int ac;
	for(ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].id==this->activityId){
			assert(this->_activity==-1);
			this->_activity=ac;
			break;
		}*/
		
	if(ac==r.nInternalActivities){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}
	
	this->_rooms.clear();
	for(const QString& rm : std::as_const(this->roomsNames)){
		//int t=r.searchRoom(rm);
		int t=r.roomsHash.value(rm, -1);

		if(t<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

			return false;
		}

		assert(t>=0);
		this->_rooms.append(t);
	}
		
	return true;
}

bool ConstraintActivityPreferredRooms::hasInactiveActivities(Rules& r)
{
	if(r.inactiveActivities.contains(this->activityId))
		return true;

	return false;
}

QString ConstraintActivityPreferredRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintActivityPreferredRooms>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Activity_Id>"+CustomFETString::number(this->activityId)+"</Activity_Id>\n";
	s+=IL3+"<Number_of_Preferred_Rooms>"+QString::number(this->roomsNames.count())+"</Number_of_Preferred_Rooms>\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++)
		s+=IL3+"<Preferred_Room>"+protect(*it)+"</Preferred_Room>\n";
		
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintActivityPreferredRooms>\n";

	return s;
}

QString ConstraintActivityPreferredRooms::getDescription(Rules& r)
{
	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Activity preferred rooms"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("Id:%1 (%2)", "%1 is activity id, %2 is detailed description of activity")
		.arg(getActivityDescription(r, this->activityId))
		.arg(getActivityDetailedDescription(r, this->activityId));

	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=translatedCommaSpace();
		s+=tr("R:%1", "Room").arg(*it);
	}

	return begin+s+end;
}

QString ConstraintActivityPreferredRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Activity preferred rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	
	s+=tr("Activity id=%1 (%2)", "%1 is activity id, %2 is detailed description of activity")
		.arg(getActivityDescription(r, this->activityId))
		.arg(getActivityDetailedDescription(r, this->activityId));
	s+="\n";
	
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=tr("Room=%1").arg(*it);
		s+="\n";
	}

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintActivityPreferredRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts

	int nbroken;
	
	bool ok=true;

	nbroken=0;

	int rm=c.rooms[this->_activity];
	if(true || rm!=UNALLOCATED_SPACE){
		int i;
		for(i=0; i<this->_rooms.count(); i++)
			if(this->_rooms.at(i)==rm)
				break;
		if(i==this->_rooms.count()){
			if(rm!=UNALLOCATED_SPACE){
				ok=false;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint activity preferred rooms broken for activity with id=%1 (%2)"
						, "%1 is activity id, %2 is detailed description of activity")
						.arg(this->activityId)
						.arg(getActivityDetailedDescription(r, this->activityId));
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100 * 1));
				
					dl.append(s);
					cl.append(weightPercentage/100 * 1);
				
					*conflictsString += s+"\n";
				}

				nbroken++;
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok);

	return weightPercentage/100 * nbroken;
}

bool ConstraintActivityPreferredRooms::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);

	if(this->activityId==aid)
		return true;
	return false;
}

bool ConstraintActivityPreferredRooms::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintActivityPreferredRooms::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityPreferredRooms::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityPreferredRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityPreferredRooms::isRelatedToRoom(const QString& r)
{
	return this->roomsNames.contains(r);
}

bool ConstraintActivityPreferredRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintActivityPreferredRooms::categoryOfSpaceConstraint()
{
	return IS_ACTIVITY_SPACE_CONSTRAINT;
}

bool ConstraintActivityPreferredRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintActivityPreferredRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintActivityPreferredRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintActivityPreferredRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetHomeRoom::ConstraintStudentsSetHomeRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_HOME_ROOM;
}

ConstraintStudentsSetHomeRoom::ConstraintStudentsSetHomeRoom(double wp, const QString& st, const QString& rm)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_HOME_ROOM;
	this->studentsName=st;
	this->roomName=rm;
}

bool ConstraintStudentsSetHomeRoom::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);

	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	//QStringList::iterator it;
	Activity* act;

	this->_activities.clear();
	
	for(int ac=0; ac<r.nInternalActivities; ac++){
		act=&r.internalActivitiesList[ac];

		//check if this activity has the corresponding students
		bool sameStudents=false;
		if(act->studentsNames.count()==1)
			if(act->studentsNames.at(0)==studentsName)
				sameStudents=true;
	
		if(!sameStudents)
			continue;
		
		this->_activities.append(ac);
	}

	//this->_room = r.searchRoom(this->roomName);
	_room=r.roomsHash.value(roomName, -1);
	if(this->_room<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));
		return false;
	}
	assert(this->_room>=0);
	
	return true;
}

bool ConstraintStudentsSetHomeRoom::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetHomeRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetHomeRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Room>"+protect(this->roomName)+"</Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetHomeRoom>\n";

	return s;
}

QString ConstraintStudentsSetHomeRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set home room"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("R:%1", "R means Room").arg(this->roomName);

	return begin+s+end;
}

QString ConstraintStudentsSetHomeRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Students set home room"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Room=%1").arg(this->roomName);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetHomeRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE) //counted as unallocated
			continue;
		
		bool ok=true;
		//if(rm!=this->_room)
		if(rm==UNSPECIFIED_ROOM) //it may be other room, from subject (activity tag) preferred room(s), which is OK
			ok=false;
		else if(rm==this->_room){
		} //OK
		else{ //other room, from subject (activity tag) pref. room(s)
			bool okk=false;
			for(const PreferredRoomsItem& it : std::as_const(activitiesPreferredRoomsList[ac]))
				if(it.preferredRooms.contains(rm))
					okk=true;
			assert(okk);
			//assert(activitiesPreferredRoomsPreferredRooms[ac].contains(rm));
		}

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint students set home room broken for activity with id %1 (%2)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id));
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
				
				*conflictsString+=s+"\n";
			}

			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	if(a->studentsNames.count()==1)
		if(a->studentsNames.at(0)==studentsName)
			return true;

	return false;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);

	return s==this->studentsName;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToRoom(const QString& r)
{
	return r==this->roomName;
}

bool ConstraintStudentsSetHomeRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetHomeRoom::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetHomeRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintStudentsSetHomeRoom::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintStudentsSetHomeRoom::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintStudentsSetHomeRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetHomeRooms::ConstraintStudentsSetHomeRooms()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_HOME_ROOMS;
}

ConstraintStudentsSetHomeRooms::ConstraintStudentsSetHomeRooms(double wp, const QString& st, const QStringList& rms)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_HOME_ROOMS;

	this->studentsName=st;

	this->roomsNames=rms;
}

bool ConstraintStudentsSetHomeRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the constraint.
	
	this->_activities.clear();

	//QStringList::iterator it;
	Activity* act;

	for(int ac=0; ac<r.nInternalActivities; ac++){
		act=&r.internalActivitiesList[ac];

		//check if this activity has the corresponding students
		bool sameStudents=false;
		if(act->studentsNames.count()==1)
			if(act->studentsNames.at(0)==studentsName)
				sameStudents=true;
	
		if(!sameStudents)
			continue;
		
		this->_activities.append(ac);
	}

	this->_rooms.clear();

	for(const QString& rm : std::as_const(this->roomsNames)){
		//int t=r.searchRoom(rm);
		int t=r.roomsHash.value(rm, -1);
		if(t<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

			return false;
		}
		else{
			assert(t>=0);
			this->_rooms.append(t);
		}
	}
	
	return true;
}

bool ConstraintStudentsSetHomeRooms::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetHomeRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetHomeRooms>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Number_of_Preferred_Rooms>"+QString::number(this->roomsNames.count())+"</Number_of_Preferred_Rooms>\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++)
		s+=IL3+"<Preferred_Room>"+protect(*it)+"</Preferred_Room>\n";
		
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetHomeRooms>\n";

	return s;
}

QString ConstraintStudentsSetHomeRooms::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set home rooms"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("St:%1", "St means students").arg(this->studentsName);

	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=translatedCommaSpace();
		s+=tr("R:%1", "R means Room").arg(*it);
	}

	return begin+s+end;
}

QString ConstraintStudentsSetHomeRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Students set home rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=tr("Room=%1").arg(*it);
		s+="\n";
	}

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetHomeRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE)
			continue;
	
		bool ok=true;
		int i;
		for(i=0; i<this->_rooms.count(); i++)
			if(this->_rooms[i]==rm)
				break;
		if(i==this->_rooms.count()){
			if(rm==UNSPECIFIED_ROOM)
				ok=false;
			else{
				bool okk=false;
				for(const PreferredRoomsItem& it : std::as_const(activitiesPreferredRoomsList[ac]))
					if(it.preferredRooms.contains(rm))
						okk=true;
				assert(okk);
				//assert(activitiesPreferredRoomsPreferredRooms[ac].contains(rm));
			}
		}

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
			
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint students set home rooms broken for activity with id %1 (%2)"
					, "%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id));
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
			
				*conflictsString+=s+"\n";
			}
			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetHomeRooms::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	if(a->studentsNames.count()==1)
		if(a->studentsNames.at(0)==studentsName)
			return true;

	return false;
}

bool ConstraintStudentsSetHomeRooms::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintStudentsSetHomeRooms::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s)
	
	return false;
}

bool ConstraintStudentsSetHomeRooms::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetHomeRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);

	return s==this->studentsName;
}

bool ConstraintStudentsSetHomeRooms::isRelatedToRoom(const QString& r)
{
	return this->roomsNames.contains(r);
}

bool ConstraintStudentsSetHomeRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetHomeRooms::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetHomeRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintStudentsSetHomeRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintStudentsSetHomeRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintStudentsSetHomeRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherHomeRoom::ConstraintTeacherHomeRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_HOME_ROOM;
}

ConstraintTeacherHomeRoom::ConstraintTeacherHomeRoom(double wp, const QString& tc, const QString& rm)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_HOME_ROOM;
	this->teacherName=tc;
	this->roomName=rm;
}

bool ConstraintTeacherHomeRoom::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);

	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	//QStringList::iterator it;
	Activity* act;

	this->_activities.clear();

	for(int ac=0; ac<r.nInternalActivities; ac++){
		act=&r.internalActivitiesList[ac];

		//check if this activity has the corresponding students
		bool sameTeacher=false;
		if(act->teachersNames.count()==1)
			if(act->teachersNames.at(0)==teacherName)
				sameTeacher=true;
	
		if(!sameTeacher)
			continue;
		
		this->_activities.append(ac);
	}

	//this->_room = r.searchRoom(this->roomName);
	_room=r.roomsHash.value(roomName, -1);
	if(this->_room<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));
		return false;
	}
	assert(this->_room>=0);
	
	return true;
}

bool ConstraintTeacherHomeRoom::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherHomeRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherHomeRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Room>"+protect(this->roomName)+"</Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherHomeRoom>\n";

	return s;
}

QString ConstraintTeacherHomeRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher home room"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("R:%1", "R means Room").arg(this->roomName);

	return begin+s+end;
}

QString ConstraintTeacherHomeRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	/*Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);*/

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Teacher home room"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Room=%1").arg(this->roomName);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}
	
	if(!richText){
		assert(!showTeacherDetails);
		return s;
	}
	
	assert(richText);
	QString s2;
	if(showTeacherDetails){
		int teacher_ID=r.searchTeacher(this->teacherName);
		if(teacher_ID>=0){
			Teacher* t=r.teachersList.at(teacher_ID);
			
			if(r.mode==MORNINGS_AFTERNOONS){
				QString mab;
				if(t->morningsAfternoonsBehavior==TEACHER_UNRESTRICTED_MORNINGS_AFTERNOONS)
					mab=tr("Unrestricted mornings/afternoons");
				else if(t->morningsAfternoonsBehavior==TEACHER_MORNING_OR_EXCLUSIVELY_AFTERNOON)
					mab=tr("Exclusive mornings/afternoons");
				else if(t->morningsAfternoonsBehavior==TEACHER_ONE_DAY_EXCEPTION)
					mab=tr("One day exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_TWO_DAYS_EXCEPTION)
					mab=tr("Two days exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_THREE_DAYS_EXCEPTION)
					mab=tr("Three days exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_FOUR_DAYS_EXCEPTION)
					mab=tr("Four days exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_FIVE_DAYS_EXCEPTION)
					mab=tr("Five days exception");
				else
					assert(0);
				s2+=tr("Mornings-afternoons behavior=%1").arg(mab);
				s2+="<br />\n";
			}
			QSet<ConstraintTeacherNotAvailableTimes*> cs=r.tnatHash.value(this->teacherName, QSet<ConstraintTeacherNotAvailableTimes*>());
			assert(cs.count()<=1);
			ConstraintTeacherNotAvailableTimes* ctr=nullptr;
			if(!cs.isEmpty())
				ctr=*cs.constBegin();
			if(ctr!=nullptr){
				if(ctr->active)
					s2+=tr("Not available time slots:")+"<br />\n";
				else
					s2+=tr("Inactive time constraint of type 'teacher not available times':")+"<br />\n";
				s2+=listsOfDaysAndHoursToTable(r, ctr->days, ctr->hours, true, true, colors);
				s2+="<br />\n";
			}
		}
	}
	
	if(!s2.isEmpty()){
		QString s1_5;
		s1_5+="<br />\n";
		s1_5+=tr("More details about the constrained teacher, %1:", "%1 is the name of the constrained teacher. After this field follow details about the"
		 " constrained teacher, such as mornings-afternoons behavior (in the Mornings/Afternoons mode) and not available time slots.").arg(this->teacherName);
		s1_5+="<br />\n";
		
		return protect4(s)+s1_5+s2;
	}
	else{
		return protect4(s)+s2;
	}
}

double ConstraintTeacherHomeRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE) //counted as unallocated
			continue;
		
		bool ok=true;
		if(rm==UNSPECIFIED_ROOM) //it may be other room, from subject (activity tag) preferred room(s), which is OK
			ok=false;
		else if(rm==this->_room){
		} //OK
		else{ //other room, from subject (activity tag) pref. room(s)
			bool okk=false;
			for(const PreferredRoomsItem& it : std::as_const(activitiesPreferredRoomsList[ac]))
				if(it.preferredRooms.contains(rm))
					okk=true;
			assert(okk);
			//assert(activitiesPreferredRoomsPreferredRooms[ac].contains(rm));
		}

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher home room broken for activity with id %1 (%2)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id));
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
				
				*conflictsString+=s+"\n";
			}

			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherHomeRoom::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	if(a->teachersNames.count()==1)
		if(a->teachersNames.at(0)==teacherName)
			return true;

	return false;
}

bool ConstraintTeacherHomeRoom::isRelatedToTeacher(const QString& t)
{
	return teacherName==t;
}

bool ConstraintTeacherHomeRoom::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherHomeRoom::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherHomeRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherHomeRoom::isRelatedToRoom(const QString& r)
{
	return r==this->roomName;
}

bool ConstraintTeacherHomeRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherHomeRoom::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherHomeRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintTeacherHomeRoom::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintTeacherHomeRoom::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintTeacherHomeRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherHomeRooms::ConstraintTeacherHomeRooms()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_HOME_ROOMS;
}

ConstraintTeacherHomeRooms::ConstraintTeacherHomeRooms(double wp, const QString& tc, const QStringList& rms)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_HOME_ROOMS;

	this->teacherName=tc;

	this->roomsNames=rms;
}

bool ConstraintTeacherHomeRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the constraint.
	
	this->_activities.clear();

	//QStringList::iterator it;
	Activity* act;

	for(int ac=0; ac<r.nInternalActivities; ac++){
		act=&r.internalActivitiesList[ac];

		//check if this activity has the corresponding students
		bool sameTeacher=false;
		if(act->teachersNames.count()==1)
			if(act->teachersNames.at(0)==teacherName)
				sameTeacher=true;
	
		if(!sameTeacher)
			continue;
		
		this->_activities.append(ac);
	}

	this->_rooms.clear();

	for(const QString& rm : std::as_const(this->roomsNames)){
		//int t=r.searchRoom(rm);
		int t=r.roomsHash.value(rm, -1);
		if(t<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

			return false;
		}
		else{
			assert(t>=0);
			this->_rooms.append(t);
		}
	}
	
	return true;
}

bool ConstraintTeacherHomeRooms::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherHomeRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherHomeRooms>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Number_of_Preferred_Rooms>"+QString::number(this->roomsNames.count())+"</Number_of_Preferred_Rooms>\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++)
		s+=IL3+"<Preferred_Room>"+protect(*it)+"</Preferred_Room>\n";
		
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherHomeRooms>\n";

	return s;
}

QString ConstraintTeacherHomeRooms::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher home rooms"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("T:%1", "T means teacher").arg(this->teacherName);

	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=translatedCommaSpace();
		s+=tr("R:%1", "R means Room").arg(*it);
	}

	return begin+s+end;
}

QString ConstraintTeacherHomeRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	/*Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);*/

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Teacher home rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=tr("Room=%1").arg(*it);
		s+="\n";
	}

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	if(!richText){
		assert(!showTeacherDetails);
		return s;
	}
	
	assert(richText);
	QString s2;
	if(showTeacherDetails){
		int teacher_ID=r.searchTeacher(this->teacherName);
		if(teacher_ID>=0){
			Teacher* t=r.teachersList.at(teacher_ID);
			
			if(r.mode==MORNINGS_AFTERNOONS){
				QString mab;
				if(t->morningsAfternoonsBehavior==TEACHER_UNRESTRICTED_MORNINGS_AFTERNOONS)
					mab=tr("Unrestricted mornings/afternoons");
				else if(t->morningsAfternoonsBehavior==TEACHER_MORNING_OR_EXCLUSIVELY_AFTERNOON)
					mab=tr("Exclusive mornings/afternoons");
				else if(t->morningsAfternoonsBehavior==TEACHER_ONE_DAY_EXCEPTION)
					mab=tr("One day exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_TWO_DAYS_EXCEPTION)
					mab=tr("Two days exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_THREE_DAYS_EXCEPTION)
					mab=tr("Three days exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_FOUR_DAYS_EXCEPTION)
					mab=tr("Four days exception");
				else if(t->morningsAfternoonsBehavior==TEACHER_FIVE_DAYS_EXCEPTION)
					mab=tr("Five days exception");
				else
					assert(0);
				s2+=tr("Mornings-afternoons behavior=%1").arg(mab);
				s2+="<br />\n";
			}
			QSet<ConstraintTeacherNotAvailableTimes*> cs=r.tnatHash.value(this->teacherName, QSet<ConstraintTeacherNotAvailableTimes*>());
			assert(cs.count()<=1);
			ConstraintTeacherNotAvailableTimes* ctr=nullptr;
			if(!cs.isEmpty())
				ctr=*cs.constBegin();
			if(ctr!=nullptr){
				if(ctr->active)
					s2+=tr("Not available time slots:")+"<br />\n";
				else
					s2+=tr("Inactive time constraint of type 'teacher not available times':")+"<br />\n";
				s2+=listsOfDaysAndHoursToTable(r, ctr->days, ctr->hours, true, true, colors);
				s2+="<br />\n";
			}
		}
	}

	if(!s2.isEmpty()){
		QString s1_5;
		s1_5+="<br />\n";
		s1_5+=tr("More details about the constrained teacher, %1:", "%1 is the name of the constrained teacher. After this field follow details about the"
		 " constrained teacher, such as mornings-afternoons behavior (in the Mornings/Afternoons mode) and not available time slots.").arg(this->teacherName);
		s1_5+="<br />\n";
		
		return protect4(s)+s1_5+s2;
	}
	else{
		return protect4(s)+s2;
	}
}

double ConstraintTeacherHomeRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE)
			continue;
	
		bool ok=true;
		int i;
		for(i=0; i<this->_rooms.count(); i++)
			if(this->_rooms[i]==rm)
				break;
		if(i==this->_rooms.count()){
			if(rm==UNSPECIFIED_ROOM)
				ok=false;
			else{
				bool okk=false;
				for(const PreferredRoomsItem& it : std::as_const(activitiesPreferredRoomsList[ac]))
					if(it.preferredRooms.contains(rm))
						okk=true;
				assert(okk);
				//	assert(activitiesPreferredRoomsPreferredRooms[ac].contains(rm));
			}
		}

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
			
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher home rooms broken for activity with id %1 (%2)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id));
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
			
				*conflictsString+=s+"\n";
			}
			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherHomeRooms::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	if(a->teachersNames.count()==1)
		if(a->teachersNames.at(0)==teacherName)
			return true;

	return false;
}

bool ConstraintTeacherHomeRooms::isRelatedToTeacher(const QString& t)
{
	return teacherName==t;
}

bool ConstraintTeacherHomeRooms::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s)
	
	return false;
}

bool ConstraintTeacherHomeRooms::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherHomeRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	return false;
}

bool ConstraintTeacherHomeRooms::isRelatedToRoom(const QString& r)
{
	return this->roomsNames.contains(r);
}

bool ConstraintTeacherHomeRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherHomeRooms::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherHomeRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintTeacherHomeRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintTeacherHomeRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintTeacherHomeRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

ConstraintSubjectPreferredRoom::ConstraintSubjectPreferredRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_SUBJECT_PREFERRED_ROOM;
}

ConstraintSubjectPreferredRoom::ConstraintSubjectPreferredRoom(double wp, const QString& subj, const QString& rm)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_SUBJECT_PREFERRED_ROOM;
	this->subjectName=subj;
	this->roomName=rm;
}

bool ConstraintSubjectPreferredRoom::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	this->_activities.clear();

	for(int ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].subjectName == this->subjectName){
			this->_activities.append(ac);
		}
	
	//this->_room = r.searchRoom(this->roomName);
	_room=r.roomsHash.value(roomName, -1);
	if(this->_room<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}
	assert(this->_room>=0);
	
	return true;
}

bool ConstraintSubjectPreferredRoom::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintSubjectPreferredRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintSubjectPreferredRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Subject>"+protect(this->subjectName)+"</Subject>\n";
	s+=IL3+"<Room>"+protect(this->roomName)+"</Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintSubjectPreferredRoom>\n";

	return s;
}

QString ConstraintSubjectPreferredRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Subject preferred room"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("S:%1", "Subject").arg(this->subjectName);s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->roomName);

	return begin+s+end;
}

QString ConstraintSubjectPreferredRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Subject preferred room"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Subject=%1").arg(this->subjectName);s+="\n";
	s+=tr("Room=%1").arg(this->roomName);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintSubjectPreferredRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE) //counted as unallocated
			continue;
		
		bool ok=true;
		if(rm!=this->_room)
			ok=false;

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint subject preferred room broken for activity with id %1 (%2)"
					, "%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id));
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
				
				*conflictsString+=s+"\n";
			}

			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintSubjectPreferredRoom::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	return a->subjectName==this->subjectName;
}

bool ConstraintSubjectPreferredRoom::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintSubjectPreferredRoom::isRelatedToSubject(const QString& s)
{
	if(this->subjectName==s)
		return true;
	return false;
}

bool ConstraintSubjectPreferredRoom::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintSubjectPreferredRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintSubjectPreferredRoom::isRelatedToRoom(const QString& r)
{
	return r==this->roomName;
}

bool ConstraintSubjectPreferredRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintSubjectPreferredRoom::categoryOfSpaceConstraint()
{
	return IS_SUBJECT_AND_TAG_SPACE_CONSTRAINT;
}

bool ConstraintSubjectPreferredRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintSubjectPreferredRoom::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintSubjectPreferredRoom::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintSubjectPreferredRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintSubjectPreferredRooms::ConstraintSubjectPreferredRooms()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_SUBJECT_PREFERRED_ROOMS;
}

ConstraintSubjectPreferredRooms::ConstraintSubjectPreferredRooms(double wp, const QString& subj, const QStringList& rms)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_SUBJECT_PREFERRED_ROOMS;
	this->subjectName=subj;
	this->roomsNames=rms;
}

bool ConstraintSubjectPreferredRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	this->_activities.clear();

	for(int ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].subjectName == this->subjectName){
			this->_activities.append(ac);
		}
	
	this->_rooms.clear();
	for(const QString& rm : std::as_const(this->roomsNames)){
		//int t=r.searchRoom(rm);
		int t=r.roomsHash.value(rm, -1);
		if(t<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

			return false;
		}
		assert(t>=0);
		this->_rooms.append(t);
	}

	return true;
}

bool ConstraintSubjectPreferredRooms::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintSubjectPreferredRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintSubjectPreferredRooms>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Subject>"+protect(this->subjectName)+"</Subject>\n";
	s+=IL3+"<Number_of_Preferred_Rooms>"+QString::number(this->roomsNames.count())+"</Number_of_Preferred_Rooms>\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++)
		s+=IL3+"<Preferred_Room>"+protect(*it)+"</Preferred_Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintSubjectPreferredRooms>\n";

	return s;
}

QString ConstraintSubjectPreferredRooms::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Subject preferred rooms"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("S:%1", "Subject").arg(this->subjectName);
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=translatedCommaSpace();
		s+=tr("R:%1", "Room").arg(*it);
	}

	return begin+s+end;
}

QString ConstraintSubjectPreferredRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Subject preferred rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Subject=%1").arg(this->subjectName);s+="\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=tr("Room=%1").arg(*it);
		s+="\n";
	}

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintSubjectPreferredRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE)
			continue;
	
		bool ok=true;
		int i;
		for(i=0; i<this->_rooms.count(); i++)
			if(this->_rooms.at(i)==rm)
				break;
		if(i==this->_rooms.count())
			ok=false;

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
			
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint subject preferred rooms broken for activity with id %1 (%2)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id));
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
			
				*conflictsString+=s+"\n";
			}
			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintSubjectPreferredRooms::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	return a->subjectName==this->subjectName;
}

bool ConstraintSubjectPreferredRooms::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintSubjectPreferredRooms::isRelatedToSubject(const QString& s)
{
	if(this->subjectName==s)
		return true;
	return false;
}

bool ConstraintSubjectPreferredRooms::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintSubjectPreferredRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintSubjectPreferredRooms::isRelatedToRoom(const QString& r)
{
	return this->roomsNames.contains(r);
}

bool ConstraintSubjectPreferredRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintSubjectPreferredRooms::categoryOfSpaceConstraint()
{
	return IS_SUBJECT_AND_TAG_SPACE_CONSTRAINT;
}

bool ConstraintSubjectPreferredRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintSubjectPreferredRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintSubjectPreferredRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintSubjectPreferredRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

ConstraintSubjectActivityTagPreferredRoom::ConstraintSubjectActivityTagPreferredRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM;
}

ConstraintSubjectActivityTagPreferredRoom::ConstraintSubjectActivityTagPreferredRoom(double wp, const QString& subj, const QString& subjTag, const QString& rm)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOM;
	this->subjectName=subj;
	this->activityTagName=subjTag;
	this->roomName=rm;
}

bool ConstraintSubjectActivityTagPreferredRoom::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	this->_activities.clear();
	
	for(int ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].subjectName == this->subjectName
		 && r.internalActivitiesList[ac].activityTagsNames.contains(this->activityTagName)){
		 	this->_activities.append(ac);
		}
		
	//this->_room = r.searchRoom(this->roomName);
	_room=r.roomsHash.value(roomName, -1);
	if(this->_room<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}
	assert(this->_room>=0);
	
	return true;
}

bool ConstraintSubjectActivityTagPreferredRoom::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintSubjectActivityTagPreferredRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintSubjectActivityTagPreferredRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Subject>"+protect(this->subjectName)+"</Subject>\n";
	s+=IL3+"<Activity_Tag>"+protect(this->activityTagName)+"</Activity_Tag>\n";
	s+=IL3+"<Room>"+protect(this->roomName)+"</Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintSubjectActivityTagPreferredRoom>\n";

	return s;
}

QString ConstraintSubjectActivityTagPreferredRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Subject activity tag preferred room"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("S:%1", "Subject").arg(this->subjectName);s+=translatedCommaSpace();
	s+=tr("AT:%1", "Activity tag").arg(this->activityTagName);s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->roomName);

	return begin+s+end;
}

QString ConstraintSubjectActivityTagPreferredRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Subject activity tag preferred room"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Subject=%1").arg(this->subjectName);s+="\n";
	s+=tr("Activity tag=%1").arg(this->activityTagName);s+="\n";
	s+=tr("Room=%1").arg(this->roomName);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintSubjectActivityTagPreferredRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE) //counted as unallocated
			continue;
		
		bool ok=true;
		if(rm!=this->_room)
			ok=false;

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint subject activity tag preferred room broken for activity with id %1 (%2) (activity tag of constraint=%3)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id))
					.arg(this->activityTagName);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
				
				*conflictsString+=s+"\n";
			}

			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	return this->subjectName==a->subjectName && a->activityTagsNames.contains(this->activityTagName);
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToSubject(const QString& s)
{
	if(this->subjectName==s)
		return true;
	return false;
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToActivityTag(const QString& s)
{
	if(this->activityTagName==s)
		return true;
	return false;
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToRoom(const QString& r)
{
	return r==this->roomName;
}

bool ConstraintSubjectActivityTagPreferredRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintSubjectActivityTagPreferredRoom::categoryOfSpaceConstraint()
{
	return IS_SUBJECT_AND_TAG_SPACE_CONSTRAINT;
}

bool ConstraintSubjectActivityTagPreferredRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintSubjectActivityTagPreferredRoom::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintSubjectActivityTagPreferredRoom::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintSubjectActivityTagPreferredRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintSubjectActivityTagPreferredRooms::ConstraintSubjectActivityTagPreferredRooms()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS;
}

ConstraintSubjectActivityTagPreferredRooms::ConstraintSubjectActivityTagPreferredRooms(double wp, const QString& subj, const QString& subjTag, const QStringList& rms)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_SUBJECT_ACTIVITY_TAG_PREFERRED_ROOMS;
	this->subjectName=subj;
	this->activityTagName=subjTag;
	this->roomsNames=rms;
}

bool ConstraintSubjectActivityTagPreferredRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	this->_activities.clear();

	for(int ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].subjectName == this->subjectName
		 && r.internalActivitiesList[ac].activityTagsNames.contains(this->activityTagName)){
			this->_activities.append(ac);
		}

	this->_rooms.clear();
	for(const QString& rm : std::as_const(roomsNames)){
		//int t=r.searchRoom(rm);
		int t=r.roomsHash.value(rm, -1);
		if(t<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

			return false;
		}
		assert(t>=0);
		this->_rooms.append(t);
	}
	
	return true;
}

bool ConstraintSubjectActivityTagPreferredRooms::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintSubjectActivityTagPreferredRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintSubjectActivityTagPreferredRooms>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Subject>"+protect(this->subjectName)+"</Subject>\n";
	s+=IL3+"<Activity_Tag>"+protect(this->activityTagName)+"</Activity_Tag>\n";
	s+=IL3+"<Number_of_Preferred_Rooms>"+QString::number(this->roomsNames.count())+"</Number_of_Preferred_Rooms>\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++)
		s+=IL3+"<Preferred_Room>"+protect(*it)+"</Preferred_Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintSubjectActivityTagPreferredRooms>\n";

	return s;
}

QString ConstraintSubjectActivityTagPreferredRooms::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Subject activity tag preferred rooms"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("S:%1", "Subject").arg(this->subjectName);s+=translatedCommaSpace();
	s+=tr("AT:%1", "Activity tag").arg(this->activityTagName);
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=translatedCommaSpace();
		s+=tr("R:%1", "Room").arg(*it);
	}

	return begin+s+end;
}

QString ConstraintSubjectActivityTagPreferredRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Subject activity tag preferred rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Subject=%1").arg(this->subjectName);s+="\n";
	s+=tr("Activity tag=%1").arg(this->activityTagName);s+="\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=tr("Room=%1").arg(*it);
		s+="\n";
	}

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintSubjectActivityTagPreferredRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE)
			continue;
	
		bool ok=true;
		int i;
		for(i=0; i<this->_rooms.count(); i++)
			if(this->_rooms.at(i)==rm)
				break;
		if(i==this->_rooms.count())
			ok=false;

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
			
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint subject activity tag preferred rooms broken for activity with id %1 (%2) (activity tag of constraint=%3)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id))
					.arg(this->activityTagName);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
			
				*conflictsString+=s+"\n";
			}
			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	return this->subjectName==a->subjectName && a->activityTagsNames.contains(this->activityTagName);
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToSubject(const QString& s)
{
	if(this->subjectName==s)
		return true;
	return false;
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToActivityTag(const QString& s)
{
	if(this->activityTagName==s)
		return true;
	return false;
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToRoom(const QString& r)
{
	return this->roomsNames.contains(r);
}

bool ConstraintSubjectActivityTagPreferredRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintSubjectActivityTagPreferredRooms::categoryOfSpaceConstraint()
{
	return IS_SUBJECT_AND_TAG_SPACE_CONSTRAINT;
}

bool ConstraintSubjectActivityTagPreferredRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintSubjectActivityTagPreferredRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintSubjectActivityTagPreferredRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintSubjectActivityTagPreferredRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

ConstraintActivityTagPreferredRoom::ConstraintActivityTagPreferredRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM;
}

ConstraintActivityTagPreferredRoom::ConstraintActivityTagPreferredRoom(double wp, const QString& subjTag, const QString& rm)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOM;
	this->activityTagName=subjTag;
	this->roomName=rm;
}

bool ConstraintActivityTagPreferredRoom::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	this->_activities.clear();

	for(int ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].activityTagsNames.contains(this->activityTagName)){
		 	this->_activities.append(ac);
		}
		
	//this->_room = r.searchRoom(this->roomName);
	_room=r.roomsHash.value(roomName, -1);
	if(this->_room<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}
	assert(this->_room>=0);
	
	return true;
}

bool ConstraintActivityTagPreferredRoom::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintActivityTagPreferredRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintActivityTagPreferredRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Activity_Tag>"+protect(this->activityTagName)+"</Activity_Tag>\n";
	s+=IL3+"<Room>"+protect(this->roomName)+"</Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintActivityTagPreferredRoom>\n";

	return s;
}

QString ConstraintActivityTagPreferredRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Activity tag preferred room"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("AT:%1", "Activity tag").arg(this->activityTagName);s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->roomName);

	return begin+s+end;
}

QString ConstraintActivityTagPreferredRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Activity tag preferred room"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Activity tag=%1").arg(this->activityTagName);s+="\n";
	s+=tr("Room=%1").arg(this->roomName);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintActivityTagPreferredRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE) //counted as unallocated
			continue;
		
		bool ok=true;
		if(rm!=this->_room)
			ok=false;

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint activity tag preferred room broken for activity with id %1 (%2) (activity tag of constraint=%3)",
					"%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id))
					.arg(this->activityTagName);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
				
				*conflictsString+=s+"\n";
			}

			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintActivityTagPreferredRoom::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	return a->activityTagsNames.contains(this->activityTagName);
}

bool ConstraintActivityTagPreferredRoom::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintActivityTagPreferredRoom::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintActivityTagPreferredRoom::isRelatedToActivityTag(const QString& s)
{
	if(this->activityTagName==s)
		return true;
	return false;
}

bool ConstraintActivityTagPreferredRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityTagPreferredRoom::isRelatedToRoom(const QString& r)
{
	return r==this->roomName;
}

bool ConstraintActivityTagPreferredRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintActivityTagPreferredRoom::categoryOfSpaceConstraint()
{
	return IS_SUBJECT_AND_TAG_SPACE_CONSTRAINT;
}

bool ConstraintActivityTagPreferredRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintActivityTagPreferredRoom::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintActivityTagPreferredRoom::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintActivityTagPreferredRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintActivityTagPreferredRooms::ConstraintActivityTagPreferredRooms()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS;
}

ConstraintActivityTagPreferredRooms::ConstraintActivityTagPreferredRooms(double wp, const QString& subjTag, const QStringList& rms)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ACTIVITY_TAG_PREFERRED_ROOMS;
	this->activityTagName=subjTag;
	this->roomsNames=rms;
}

bool ConstraintActivityTagPreferredRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	//This procedure computes the internal list of all the activities
	//which correspond to the subject of the constraint.
	
	this->_activities.clear();

	for(int ac=0; ac<r.nInternalActivities; ac++)
		if(r.internalActivitiesList[ac].activityTagsNames.contains(this->activityTagName)){
			this->_activities.append(ac);
		}

	this->_rooms.clear();
	for(const QString& rm : std::as_const(roomsNames)){
		//int t=r.searchRoom(rm);
		int t=r.roomsHash.value(rm, -1);
		if(t<0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
				tr("Following constraint is wrong:\n%1").arg(this->getDetailedDescription(r)));

			return false;
		}
		assert(t>=0);
		this->_rooms.append(t);
	}
	
	return true;
}

bool ConstraintActivityTagPreferredRooms::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintActivityTagPreferredRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintActivityTagPreferredRooms>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Activity_Tag>"+protect(this->activityTagName)+"</Activity_Tag>\n";
	s+=IL3+"<Number_of_Preferred_Rooms>"+QString::number(this->roomsNames.count())+"</Number_of_Preferred_Rooms>\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++)
		s+=IL3+"<Preferred_Room>"+protect(*it)+"</Preferred_Room>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintActivityTagPreferredRooms>\n";

	return s;
}

QString ConstraintActivityTagPreferredRooms::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Activity tag preferred rooms"); s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("AT:%1", "Activity tag").arg(this->activityTagName);
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=translatedCommaSpace();
		s+=tr("R:%1", "Room").arg(*it);
	}

	return begin+s+end;
}

QString ConstraintActivityTagPreferredRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Activity tag preferred rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Activity tag=%1").arg(this->activityTagName);s+="\n";
	for(QStringList::const_iterator it=this->roomsNames.constBegin(); it!=this->roomsNames.constEnd(); it++){
		s+=tr("Room=%1").arg(*it);
		s+="\n";
	}

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintActivityTagPreferredRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts.
	//The fastest way seems to iterate over all activities
	//involved in this constraint (share the subject and activity tag of this constraint),
	//find the scheduled room and check to see if this
	//room is accepted or not.

	int nbroken;
	
	bool ok2=true;

	nbroken=0;
	for(int ac : std::as_const(this->_activities)){
		int rm=c.rooms[ac];
		if(rm==UNALLOCATED_SPACE)
			continue;
	
		bool ok=true;
		int i;
		for(i=0; i<this->_rooms.count(); i++)
			if(this->_rooms.at(i)==rm)
				break;
		if(i==this->_rooms.count())
			ok=false;

		if(!ok){
			if(rm!=UNALLOCATED_SPACE)
				ok2=false;
			
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint activity tag preferred rooms broken for activity with id %1 (%2) (activity tag of constraint=%3)"
					, "%1 is activity id, %2 is detailed description of activity")
					.arg(r.internalActivitiesList[ac].id)
					.arg(getActivityDetailedDescription(r, r.internalActivitiesList[ac].id))
					.arg(this->activityTagName);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* 1));
				
				dl.append(s);
				cl.append(weightPercentage/100* 1);
			
				*conflictsString+=s+"\n";
			}
			nbroken++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(ok2);

	return weightPercentage/100 * nbroken;
}

bool ConstraintActivityTagPreferredRooms::isRelatedToActivity(Rules& r, int aid)
{
	Activity* a=r.activitiesPointerHash.value(aid, nullptr);
	assert(a!=nullptr);

	return a->activityTagsNames.contains(this->activityTagName);
}

bool ConstraintActivityTagPreferredRooms::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintActivityTagPreferredRooms::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintActivityTagPreferredRooms::isRelatedToActivityTag(const QString& s)
{
	if(this->activityTagName==s)
		return true;
	return false;
}

bool ConstraintActivityTagPreferredRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivityTagPreferredRooms::isRelatedToRoom(const QString& r)
{
	return this->roomsNames.contains(r);
}

bool ConstraintActivityTagPreferredRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintActivityTagPreferredRooms::categoryOfSpaceConstraint()
{
	return IS_SUBJECT_AND_TAG_SPACE_CONSTRAINT;
}

bool ConstraintActivityTagPreferredRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintActivityTagPreferredRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintActivityTagPreferredRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintActivityTagPreferredRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxBuildingChangesPerDay::ConstraintStudentsSetMaxBuildingChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY;
}

ConstraintStudentsSetMaxBuildingChangesPerDay::ConstraintStudentsSetMaxBuildingChangesPerDay(double wp, const QString& st, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY;
	this->studentsName=st;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max building changes per day is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxBuildingChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxBuildingChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxBuildingChangesPerDay>\n";

	return s;
}

QString ConstraintStudentsSetMaxBuildingChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max building changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxBuildingChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum building changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxBuildingChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
	
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max building changes per day broken for students=%1 on day %2")
						.arg(this->studentsName)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxBuildingChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxBuildingChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxBuildingChangesPerDay::ConstraintStudentsMaxBuildingChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY;
}

ConstraintStudentsMaxBuildingChangesPerDay::ConstraintStudentsMaxBuildingChangesPerDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
	
	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxBuildingChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxBuildingChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxBuildingChangesPerDay>\n";

	return s;
}

QString ConstraintStudentsMaxBuildingChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max building changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxBuildingChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum building changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxBuildingChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
						
			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max building changes per day broken for students=%1 on day %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxBuildingChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxBuildingChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxBuildingChangesPerWeek::ConstraintStudentsSetMaxBuildingChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_WEEK;
}

ConstraintStudentsSetMaxBuildingChangesPerWeek::ConstraintStudentsSetMaxBuildingChangesPerWeek(double wp, const QString& st, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_WEEK;
	this->studentsName=st;
	this->maxBuildingChangesPerWeek=mc;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max building changes per week is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxBuildingChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxBuildingChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Max_Building_Changes_Per_Week>"+CustomFETString::number(this->maxBuildingChangesPerWeek)+"</Max_Building_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxBuildingChangesPerWeek>\n";

	return s;
}

QString ConstraintStudentsSetMaxBuildingChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max building changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerWeek);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxBuildingChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum building changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Maximum building changes per week=%1").arg(this->maxBuildingChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxBuildingChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		int n_changes=0;
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
		}
		
		if(n_changes>this->maxBuildingChangesPerWeek){
			nbroken+=-this->maxBuildingChangesPerWeek+n_changes;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint students set max building changes per week broken for students=%1")
					.arg(this->studentsName);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerWeek+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxBuildingChangesPerWeek+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxBuildingChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxBuildingChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxBuildingChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxBuildingChangesPerWeek::ConstraintStudentsMaxBuildingChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_WEEK;
}

ConstraintStudentsMaxBuildingChangesPerWeek::ConstraintStudentsMaxBuildingChangesPerWeek(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_WEEK;
	this->maxBuildingChangesPerWeek=mc;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);

	Q_UNUSED(r);

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxBuildingChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxBuildingChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Building_Changes_Per_Week>"+CustomFETString::number(this->maxBuildingChangesPerWeek)+"</Max_Building_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxBuildingChangesPerWeek>\n";

	return s;
}

QString ConstraintStudentsMaxBuildingChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max building changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerWeek);

	return begin+s+end;
}

QString ConstraintStudentsMaxBuildingChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum building changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum building changes per week=%1").arg(this->maxBuildingChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxBuildingChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		int n_changes=0;
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
		}
		
		if(n_changes>this->maxBuildingChangesPerWeek){
			nbroken+=-this->maxBuildingChangesPerWeek+n_changes;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint students max building changes per week broken for students=%1")
					.arg(r.internalSubgroupsList[sbg]->name);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerWeek+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxBuildingChangesPerWeek+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxBuildingChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxBuildingChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxBuildingChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMinGapsBetweenBuildingChanges::ConstraintStudentsSetMinGapsBetweenBuildingChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
}

ConstraintStudentsSetMinGapsBetweenBuildingChanges::ConstraintStudentsSetMinGapsBetweenBuildingChanges(double wp, const QString& st, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
	this->studentsName=st;
	this->minGapsBetweenBuildingChanges=mg;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set min gaps between building changes is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMinGapsBetweenBuildingChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMinGapsBetweenBuildingChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Min_Gaps_Between_Building_Changes>"+CustomFETString::number(this->minGapsBetweenBuildingChanges)+"</Min_Gaps_Between_Building_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMinGapsBetweenBuildingChanges>\n";

	return s;
}

QString ConstraintStudentsSetMinGapsBetweenBuildingChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set min gaps between building changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenBuildingChanges);

	return begin+s+end;
}

QString ConstraintStudentsSetMinGapsBetweenBuildingChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set minimum gaps between building changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Minimum gaps between building changes=%1").arg(this->minGapsBetweenBuildingChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMinGapsBetweenBuildingChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int h2;
			for(h2=0; h2<r.nHoursPerDay; h2++)
				if(crtBuildingsTimetable[d2][h2]!=-1)
					break;

			int crt_building=-1;					
			if(h2<r.nHoursPerDay)
				crt_building=crtBuildingsTimetable[d2][h2];
			
			int cnt_gaps=0;
			
			for(h2++; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crtBuildingsTimetable[d2][h2]==crt_building)
						cnt_gaps=0;
					else{
						if(cnt_gaps<this->minGapsBetweenBuildingChanges){
							nbroken++;
						
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint students set min gaps between building changes broken for students=%1 on day %2")
									.arg(this->studentsName)
									.arg(r.daysOfTheWeek[d2]);
								s += ". ";
								s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
					
								dl.append(s);
								cl.append(weightPercentage/100*1);
						
								*conflictsString+=s+"\n";
							}
						}
						
						crt_building=crtBuildingsTimetable[d2][h2];
						cnt_gaps=0;
					}
				}
				else
					cnt_gaps++;
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMinGapsBetweenBuildingChanges::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMinGapsBetweenBuildingChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		minGapsBetweenBuildingChanges=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMinGapsBetweenBuildingChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMinGapsBetweenBuildingChanges::ConstraintStudentsMinGapsBetweenBuildingChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
}

ConstraintStudentsMinGapsBetweenBuildingChanges::ConstraintStudentsMinGapsBetweenBuildingChanges(double wp, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
	this->minGapsBetweenBuildingChanges=mg;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
		
	return true;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMinGapsBetweenBuildingChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMinGapsBetweenBuildingChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Min_Gaps_Between_Building_Changes>"+CustomFETString::number(this->minGapsBetweenBuildingChanges)+"</Min_Gaps_Between_Building_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMinGapsBetweenBuildingChanges>\n";

	return s;
}

QString ConstraintStudentsMinGapsBetweenBuildingChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students min gaps between building changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenBuildingChanges);

	return begin+s+end;
}

QString ConstraintStudentsMinGapsBetweenBuildingChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students minimum gaps between building changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Minimum gaps between building changes=%1").arg(this->minGapsBetweenBuildingChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMinGapsBetweenBuildingChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int h2;
			for(h2=0; h2<r.nHoursPerDay; h2++)
				if(crtBuildingsTimetable[d2][h2]!=-1)
					break;

			int crt_building=-1;					
			if(h2<r.nHoursPerDay)
				crt_building=crtBuildingsTimetable[d2][h2];
			
			int cnt_gaps=0;
			
			for(h2++; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crtBuildingsTimetable[d2][h2]==crt_building)
						cnt_gaps=0;
					else{
						if(cnt_gaps<this->minGapsBetweenBuildingChanges){
							nbroken++;
						
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint students min gaps between building changes broken for students=%1 on day %2")
									.arg(r.internalSubgroupsList[sbg]->name)
									.arg(r.daysOfTheWeek[d2]);
								s += ". ";
								s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
					
								dl.append(s);
								cl.append(weightPercentage/100*1);
						
								*conflictsString+=s+"\n";
							}
						}
						
						crt_building=crtBuildingsTimetable[d2][h2];
						cnt_gaps=0;
					}
				}
				else
					cnt_gaps++;
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return true;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMinGapsBetweenBuildingChanges::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMinGapsBetweenBuildingChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		minGapsBetweenBuildingChanges=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMinGapsBetweenBuildingChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxBuildingChangesPerDay::ConstraintTeacherMaxBuildingChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY;
}

ConstraintTeacherMaxBuildingChangesPerDay::ConstraintTeacherMaxBuildingChangesPerDay(double wp, const QString& tc, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY;
	this->teacherName=tc;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max building changes per day is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxBuildingChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxBuildingChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxBuildingChangesPerDay>\n";

	return s;
}

QString ConstraintTeacherMaxBuildingChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max building changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxBuildingChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum building changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxBuildingChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtBuildingsTimetable[d2][h2]=-1;
	
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtBuildingsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
				}
			}
		}
	/////////////
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int crt_building=-1;
		int n_changes=0;
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtBuildingsTimetable[d2][h2]!=-1){
				if(crt_building!=crtBuildingsTimetable[d2][h2]){
					if(crt_building!=-1)
						n_changes++;
					crt_building=crtBuildingsTimetable[d2][h2];
				}
			}
		}
		
		if(n_changes>this->maxBuildingChangesPerDay){
			nbroken+=-this->maxBuildingChangesPerDay+n_changes;
	
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max building changes per day broken for teacher=%1 on day %2")
					.arg(this->teacherName)
					.arg(r.daysOfTheWeek[d2]);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxBuildingChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxBuildingChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxBuildingChangesPerDay::ConstraintTeachersMaxBuildingChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY;
}

ConstraintTeachersMaxBuildingChangesPerDay::ConstraintTeachersMaxBuildingChangesPerDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxBuildingChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxBuildingChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxBuildingChangesPerDay>\n";

	return s;
}

QString ConstraintTeachersMaxBuildingChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max building changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxBuildingChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum building changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxBuildingChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max building changes per day broken for teacher=%1 on day %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxBuildingChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxBuildingChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxBuildingChangesPerWeek::ConstraintTeacherMaxBuildingChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_WEEK;
}

ConstraintTeacherMaxBuildingChangesPerWeek::ConstraintTeacherMaxBuildingChangesPerWeek(double wp, const QString& tc, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_WEEK;
	this->teacherName=tc;
	this->maxBuildingChangesPerWeek=mc;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max building changes per week is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxBuildingChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxBuildingChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Max_Building_Changes_Per_Week>"+CustomFETString::number(this->maxBuildingChangesPerWeek)+"</Max_Building_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxBuildingChangesPerWeek>\n";

	return s;
}

QString ConstraintTeacherMaxBuildingChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max building changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerWeek);

	return begin+s+end;
}

QString ConstraintTeacherMaxBuildingChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum building changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Maximum building changes per week=%1").arg(this->maxBuildingChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxBuildingChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtBuildingsTimetable[d2][h2]=-1;
			
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtBuildingsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
				}
			}
		}
	/////////////
	
	int n_changes=0;

	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int crt_building=-1;
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtBuildingsTimetable[d2][h2]!=-1){
				if(crt_building!=crtBuildingsTimetable[d2][h2]){
					if(crt_building!=-1)
						n_changes++;
					crt_building=crtBuildingsTimetable[d2][h2];
				}
			}
		}
	}
	
	if(n_changes>this->maxBuildingChangesPerWeek){
		nbroken+=n_changes-this->maxBuildingChangesPerWeek;
	
		if(conflictsString!=nullptr){
			QString s=tr("Space constraint teacher max building changes per week broken for teacher=%1")
				.arg(this->teacherName);
			s += ". ";
			s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (n_changes-maxBuildingChangesPerWeek)));
			
			dl.append(s);
			cl.append(weightPercentage/100* (n_changes-maxBuildingChangesPerWeek));
		
			*conflictsString+=s+"\n";
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxBuildingChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxBuildingChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxBuildingChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxBuildingChangesPerWeek::ConstraintTeachersMaxBuildingChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_WEEK;
}

ConstraintTeachersMaxBuildingChangesPerWeek::ConstraintTeachersMaxBuildingChangesPerWeek(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_WEEK;
	this->maxBuildingChangesPerWeek=mc;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxBuildingChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxBuildingChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Building_Changes_Per_Week>"+CustomFETString::number(this->maxBuildingChangesPerWeek)+"</Max_Building_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxBuildingChangesPerWeek>\n";

	return s;
}

QString ConstraintTeachersMaxBuildingChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max building changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerWeek);

	return begin+s+end;
}

QString ConstraintTeachersMaxBuildingChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum building changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum building changes per week=%1").arg(this->maxBuildingChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxBuildingChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		int n_changes=0;

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
		}
		
		if(n_changes>this->maxBuildingChangesPerWeek){
			nbroken+=n_changes-this->maxBuildingChangesPerWeek;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teachers max building changes per week broken for teacher=%1")
					.arg(r.internalTeachersList[tch]->name);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (n_changes-maxBuildingChangesPerWeek)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (n_changes-maxBuildingChangesPerWeek));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxBuildingChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxBuildingChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxBuildingChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxBuildingChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMinGapsBetweenBuildingChanges::ConstraintTeacherMinGapsBetweenBuildingChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
}

ConstraintTeacherMinGapsBetweenBuildingChanges::ConstraintTeacherMinGapsBetweenBuildingChanges(double wp, const QString& tc, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
	this->teacherName=tc;
	this->minGapsBetweenBuildingChanges=mg;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher min gaps between building changes is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMinGapsBetweenBuildingChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMinGapsBetweenBuildingChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Min_Gaps_Between_Building_Changes>"+CustomFETString::number(this->minGapsBetweenBuildingChanges)+"</Min_Gaps_Between_Building_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMinGapsBetweenBuildingChanges>\n";

	return s;
}

QString ConstraintTeacherMinGapsBetweenBuildingChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher min gaps between building changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenBuildingChanges);

	return begin+s+end;
}

QString ConstraintTeacherMinGapsBetweenBuildingChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher minimum gaps between building changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Minimum gaps between building changes=%1").arg(this->minGapsBetweenBuildingChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMinGapsBetweenBuildingChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtBuildingsTimetable[d2][h2]=-1;
			
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtBuildingsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
				}
			}
		}
	/////////////
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int h2;
		for(h2=0; h2<r.nHoursPerDay; h2++)
			if(crtBuildingsTimetable[d2][h2]!=-1)
				break;

		int crt_building=-1;					
		if(h2<r.nHoursPerDay)
			crt_building=crtBuildingsTimetable[d2][h2];
		
		int cnt_gaps=0;
		
		for(h2++; h2<r.nHoursPerDay; h2++){
			if(crtBuildingsTimetable[d2][h2]!=-1){
				if(crtBuildingsTimetable[d2][h2]==crt_building)
					cnt_gaps=0;
				else{
					if(cnt_gaps<this->minGapsBetweenBuildingChanges){
						nbroken++;
					
						if(conflictsString!=nullptr){
							QString s=tr("Space constraint teacher min gaps between building changes broken for teacher=%1 on day %2")
								.arg(this->teacherName)
								.arg(r.daysOfTheWeek[d2]);
							s += ". ";
							s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
				
							dl.append(s);
							cl.append(weightPercentage/100*1);
					
							*conflictsString+=s+"\n";
						}
					}
					
					crt_building=crtBuildingsTimetable[d2][h2];
					cnt_gaps=0;
				}
			}
			else
				cnt_gaps++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMinGapsBetweenBuildingChanges::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMinGapsBetweenBuildingChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		minGapsBetweenBuildingChanges=r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMinGapsBetweenBuildingChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMinGapsBetweenBuildingChanges::ConstraintTeachersMinGapsBetweenBuildingChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
}

ConstraintTeachersMinGapsBetweenBuildingChanges::ConstraintTeachersMinGapsBetweenBuildingChanges(double wp, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_BUILDING_CHANGES;
	this->minGapsBetweenBuildingChanges=mg;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMinGapsBetweenBuildingChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMinGapsBetweenBuildingChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Min_Gaps_Between_Building_Changes>"+CustomFETString::number(this->minGapsBetweenBuildingChanges)+"</Min_Gaps_Between_Building_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMinGapsBetweenBuildingChanges>\n";

	return s;
}

QString ConstraintTeachersMinGapsBetweenBuildingChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers min gaps between building changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenBuildingChanges);

	return begin+s+end;
}

QString ConstraintTeachersMinGapsBetweenBuildingChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers minimum gaps between building changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Minimum gaps between building changes=%1").arg(this->minGapsBetweenBuildingChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMinGapsBetweenBuildingChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int h2;
			for(h2=0; h2<r.nHoursPerDay; h2++)
				if(crtBuildingsTimetable[d2][h2]!=-1)
					break;

			int crt_building=-1;					
			if(h2<r.nHoursPerDay)
				crt_building=crtBuildingsTimetable[d2][h2];
				
			int cnt_gaps=0;
			
			for(h2++; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crtBuildingsTimetable[d2][h2]==crt_building)
						cnt_gaps=0;
					else{
						if(cnt_gaps<this->minGapsBetweenBuildingChanges){
							nbroken++;
					
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint teachers min gaps between building changes broken for teacher=%1 on day %2")
									.arg(r.internalTeachersList[tch]->name)
									.arg(r.daysOfTheWeek[d2]);
								s += ". ";
								s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
					
								dl.append(s);
								cl.append(weightPercentage/100*1);
						
								*conflictsString+=s+"\n";
							}
						}
					
						crt_building=crtBuildingsTimetable[d2][h2];
						cnt_gaps=0;
					}
				}
				else
					cnt_gaps++;
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return true;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMinGapsBetweenBuildingChanges::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMinGapsBetweenBuildingChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenBuildingChanges>r.nHoursPerDay)
		minGapsBetweenBuildingChanges=r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMinGapsBetweenBuildingChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

//2019-11-14
/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxRoomChangesPerDay::ConstraintStudentsSetMaxRoomChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY;
}

ConstraintStudentsSetMaxRoomChangesPerDay::ConstraintStudentsSetMaxRoomChangesPerDay(double wp, const QString& st, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY;
	this->studentsName=st;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max room changes per day is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxRoomChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxRoomChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxRoomChangesPerDay>\n";

	return s;
}

QString ConstraintStudentsSetMaxRoomChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max room changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxRoomChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum room changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxRoomChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
	
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max room changes per day broken for students=%1 on day %2")
						.arg(this->studentsName)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxRoomChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxRoomChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxRoomChangesPerDay::ConstraintStudentsMaxRoomChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY;
}

ConstraintStudentsMaxRoomChangesPerDay::ConstraintStudentsMaxRoomChangesPerDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintStudentsMaxRoomChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
	
	return true;
}

bool ConstraintStudentsMaxRoomChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxRoomChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxRoomChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxRoomChangesPerDay>\n";

	return s;
}

QString ConstraintStudentsMaxRoomChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max room changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxRoomChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum room changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxRoomChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max room changes per day broken for students=%1 on day %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return true;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxRoomChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxRoomChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxRoomChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxRoomChangesPerWeek::ConstraintStudentsSetMaxRoomChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_WEEK;
}

ConstraintStudentsSetMaxRoomChangesPerWeek::ConstraintStudentsSetMaxRoomChangesPerWeek(double wp, const QString& st, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_WEEK;
	this->studentsName=st;
	this->maxRoomChangesPerWeek=mc;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max room changes per week is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxRoomChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxRoomChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Max_Room_Changes_Per_Week>"+CustomFETString::number(this->maxRoomChangesPerWeek)+"</Max_Room_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxRoomChangesPerWeek>\n";

	return s;
}

QString ConstraintStudentsSetMaxRoomChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max room changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerWeek);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxRoomChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum room changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Maximum room changes per week=%1").arg(this->maxRoomChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxRoomChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		int n_changes=0;
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
		}
		
		if(n_changes>this->maxRoomChangesPerWeek){
			nbroken+=-this->maxRoomChangesPerWeek+n_changes;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint students set max room changes per week broken for students=%1")
					.arg(this->studentsName);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerWeek+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxRoomChangesPerWeek+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxRoomChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxRoomChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxRoomChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxRoomChangesPerWeek::ConstraintStudentsMaxRoomChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_WEEK;
}

ConstraintStudentsMaxRoomChangesPerWeek::ConstraintStudentsMaxRoomChangesPerWeek(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_WEEK;
	this->maxRoomChangesPerWeek=mc;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);

	Q_UNUSED(r);

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxRoomChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxRoomChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Room_Changes_Per_Week>"+CustomFETString::number(this->maxRoomChangesPerWeek)+"</Max_Room_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxRoomChangesPerWeek>\n";

	return s;
}

QString ConstraintStudentsMaxRoomChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max room changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerWeek);

	return begin+s+end;
}

QString ConstraintStudentsMaxRoomChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum room changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum room changes per week=%1").arg(this->maxRoomChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxRoomChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		int n_changes=0;
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
		}
		
		if(n_changes>this->maxRoomChangesPerWeek){
			nbroken+=-this->maxRoomChangesPerWeek+n_changes;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint students max room changes per week broken for students=%1")
					.arg(r.internalSubgroupsList[sbg]->name);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerWeek+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxRoomChangesPerWeek+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxRoomChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxRoomChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxRoomChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMinGapsBetweenRoomChanges::ConstraintStudentsSetMinGapsBetweenRoomChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_ROOM_CHANGES;
}

ConstraintStudentsSetMinGapsBetweenRoomChanges::ConstraintStudentsSetMinGapsBetweenRoomChanges(double wp, const QString& st, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MIN_GAPS_BETWEEN_ROOM_CHANGES;
	this->studentsName=st;
	this->minGapsBetweenRoomChanges=mg;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set min gaps between room changes is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMinGapsBetweenRoomChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMinGapsBetweenRoomChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Min_Gaps_Between_Room_Changes>"+CustomFETString::number(this->minGapsBetweenRoomChanges)+"</Min_Gaps_Between_Room_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMinGapsBetweenRoomChanges>\n";

	return s;
}

QString ConstraintStudentsSetMinGapsBetweenRoomChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set min gaps between room changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenRoomChanges);

	return begin+s+end;
}

QString ConstraintStudentsSetMinGapsBetweenRoomChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set minimum gaps between room changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Minimum gaps between room changes=%1").arg(this->minGapsBetweenRoomChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMinGapsBetweenRoomChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int h2;
			for(h2=0; h2<r.nHoursPerDay; h2++)
				if(crtRoomsTimetable[d2][h2]!=-1)
					break;

			int crt_room=-1;
			if(h2<r.nHoursPerDay)
				crt_room=crtRoomsTimetable[d2][h2];
			
			int cnt_gaps=0;
			
			for(h2++; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crtRoomsTimetable[d2][h2]==crt_room)
						cnt_gaps=0;
					else{
						if(cnt_gaps<this->minGapsBetweenRoomChanges){
							nbroken++;
						
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint students set min gaps between room changes broken for students=%1 on day %2")
									.arg(this->studentsName)
									.arg(r.daysOfTheWeek[d2]);
								s += ". ";
								s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
					
								dl.append(s);
								cl.append(weightPercentage/100*1);
						
								*conflictsString+=s+"\n";
							}
						}
						
						crt_room=crtRoomsTimetable[d2][h2];
						cnt_gaps=0;
					}
				}
				else
					cnt_gaps++;
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMinGapsBetweenRoomChanges::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMinGapsBetweenRoomChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		minGapsBetweenRoomChanges=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMinGapsBetweenRoomChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMinGapsBetweenRoomChanges::ConstraintStudentsMinGapsBetweenRoomChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_ROOM_CHANGES;
}

ConstraintStudentsMinGapsBetweenRoomChanges::ConstraintStudentsMinGapsBetweenRoomChanges(double wp, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MIN_GAPS_BETWEEN_ROOM_CHANGES;
	this->minGapsBetweenRoomChanges=mg;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
		
	return true;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMinGapsBetweenRoomChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMinGapsBetweenRoomChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Min_Gaps_Between_Room_Changes>"+CustomFETString::number(this->minGapsBetweenRoomChanges)+"</Min_Gaps_Between_Room_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMinGapsBetweenRoomChanges>\n";

	return s;
}

QString ConstraintStudentsMinGapsBetweenRoomChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students min gaps between room changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenRoomChanges);

	return begin+s+end;
}

QString ConstraintStudentsMinGapsBetweenRoomChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students minimum gaps between room changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Minimum gaps between room changes=%1").arg(this->minGapsBetweenRoomChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMinGapsBetweenRoomChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int h2;
			for(h2=0; h2<r.nHoursPerDay; h2++)
				if(crtRoomsTimetable[d2][h2]!=-1)
					break;

			int crt_room=-1;
			if(h2<r.nHoursPerDay)
				crt_room=crtRoomsTimetable[d2][h2];
			
			int cnt_gaps=0;
			
			for(h2++; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crtRoomsTimetable[d2][h2]==crt_room)
						cnt_gaps=0;
					else{
						if(cnt_gaps<this->minGapsBetweenRoomChanges){
							nbroken++;
						
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint students min gaps between room changes broken for students=%1 on day %2")
									.arg(r.internalSubgroupsList[sbg]->name)
									.arg(r.daysOfTheWeek[d2]);
								s += ". ";
								s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
					
								dl.append(s);
								cl.append(weightPercentage/100*1);
						
								*conflictsString+=s+"\n";
							}
						}
						
						crt_room=crtRoomsTimetable[d2][h2];
						cnt_gaps=0;
					}
				}
				else
					cnt_gaps++;
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return true;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMinGapsBetweenRoomChanges::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMinGapsBetweenRoomChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		minGapsBetweenRoomChanges=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMinGapsBetweenRoomChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxRoomChangesPerDay::ConstraintTeacherMaxRoomChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY;
}

ConstraintTeacherMaxRoomChangesPerDay::ConstraintTeacherMaxRoomChangesPerDay(double wp, const QString& tc, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY;
	this->teacherName=tc;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintTeacherMaxRoomChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max room changes per day is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxRoomChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxRoomChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxRoomChangesPerDay>\n";

	return s;
}

QString ConstraintTeacherMaxRoomChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max room changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxRoomChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum room changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxRoomChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2]=-1;
			
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtRoomsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
				}
			}
		}
	/////////////
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int crt_room=-1;
		int n_changes=0;
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtRoomsTimetable[d2][h2]!=-1){
				if(crt_room!=crtRoomsTimetable[d2][h2]){
					if(crt_room!=-1)
						n_changes++;
					crt_room=crtRoomsTimetable[d2][h2];
				}
			}
		}
		
		if(n_changes>this->maxRoomChangesPerDay){
			nbroken+=-this->maxRoomChangesPerDay+n_changes;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max room changes per day broken for teacher=%1 on day %2")
					.arg(this->teacherName)
					.arg(r.daysOfTheWeek[d2]);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxRoomChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxRoomChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxRoomChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxRoomChangesPerDay::ConstraintTeachersMaxRoomChangesPerDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY;
}

ConstraintTeachersMaxRoomChangesPerDay::ConstraintTeachersMaxRoomChangesPerDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintTeachersMaxRoomChangesPerDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxRoomChangesPerDay::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxRoomChangesPerDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxRoomChangesPerDay>\n";

	return s;
}

QString ConstraintTeachersMaxRoomChangesPerDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max room changes per day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxRoomChangesPerDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum room changes per day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxRoomChangesPerDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
					
			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max room changes per day broken for teacher=%1 on day %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxRoomChangesPerDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxRoomChangesPerDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxRoomChangesPerDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxRoomChangesPerWeek::ConstraintTeacherMaxRoomChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_WEEK;
}

ConstraintTeacherMaxRoomChangesPerWeek::ConstraintTeacherMaxRoomChangesPerWeek(double wp, const QString& tc, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_WEEK;
	this->teacherName=tc;
	this->maxRoomChangesPerWeek=mc;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max room changes per week is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxRoomChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxRoomChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Max_Room_Changes_Per_Week>"+CustomFETString::number(this->maxRoomChangesPerWeek)+"</Max_Room_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxRoomChangesPerWeek>\n";

	return s;
}

QString ConstraintTeacherMaxRoomChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max room changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerWeek);

	return begin+s+end;
}

QString ConstraintTeacherMaxRoomChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum room changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Maximum room changes per week=%1").arg(this->maxRoomChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxRoomChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2]=-1;
	
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtRoomsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
				}
			}
		}
	/////////////
	
	int n_changes=0;

	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int crt_room=-1;
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtRoomsTimetable[d2][h2]!=-1){
				if(crt_room!=crtRoomsTimetable[d2][h2]){
					if(crt_room!=-1)
						n_changes++;
					crt_room=crtRoomsTimetable[d2][h2];
				}
			}
		}
	}
	
	if(n_changes>this->maxRoomChangesPerWeek){
		nbroken+=n_changes-this->maxRoomChangesPerWeek;
	
		if(conflictsString!=nullptr){
			QString s=tr("Space constraint teacher max room changes per week broken for teacher=%1")
				.arg(this->teacherName);
			s += ". ";
			s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (n_changes-maxRoomChangesPerWeek)));
			
			dl.append(s);
			cl.append(weightPercentage/100* (n_changes-maxRoomChangesPerWeek));
		
			*conflictsString+=s+"\n";
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxRoomChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxRoomChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxRoomChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxRoomChangesPerWeek::ConstraintTeachersMaxRoomChangesPerWeek()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_WEEK;
}

ConstraintTeachersMaxRoomChangesPerWeek::ConstraintTeachersMaxRoomChangesPerWeek(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_WEEK;
	this->maxRoomChangesPerWeek=mc;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxRoomChangesPerWeek::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxRoomChangesPerWeek>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Room_Changes_Per_Week>"+CustomFETString::number(this->maxRoomChangesPerWeek)+"</Max_Room_Changes_Per_Week>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxRoomChangesPerWeek>\n";

	return s;
}

QString ConstraintTeachersMaxRoomChangesPerWeek::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max room changes per week"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerWeek);

	return begin+s+end;
}

QString ConstraintTeachersMaxRoomChangesPerWeek::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum room changes per week"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum room changes per week=%1").arg(this->maxRoomChangesPerWeek);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxRoomChangesPerWeek::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		int n_changes=0;

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
		}
		
		if(n_changes>this->maxRoomChangesPerWeek){
			nbroken+=n_changes-this->maxRoomChangesPerWeek;
		
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teachers max room changes per week broken for teacher=%1")
					.arg(r.internalTeachersList[tch]->name);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (n_changes-maxRoomChangesPerWeek)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (n_changes-maxRoomChangesPerWeek));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return true;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxRoomChangesPerWeek::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerWeek::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(maxRoomChangesPerWeek>r.nDaysPerWeek*r.nHoursPerDay)
		maxRoomChangesPerWeek=r.nDaysPerWeek*r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxRoomChangesPerWeek::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMinGapsBetweenRoomChanges::ConstraintTeacherMinGapsBetweenRoomChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_ROOM_CHANGES;
}

ConstraintTeacherMinGapsBetweenRoomChanges::ConstraintTeacherMinGapsBetweenRoomChanges(double wp, const QString& tc, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MIN_GAPS_BETWEEN_ROOM_CHANGES;
	this->teacherName=tc;
	this->minGapsBetweenRoomChanges=mg;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher min gaps between room changes is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMinGapsBetweenRoomChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMinGapsBetweenRoomChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Min_Gaps_Between_Room_Changes>"+CustomFETString::number(this->minGapsBetweenRoomChanges)+"</Min_Gaps_Between_Room_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMinGapsBetweenRoomChanges>\n";

	return s;
}

QString ConstraintTeacherMinGapsBetweenRoomChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher min gaps between room changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenRoomChanges);

	return begin+s+end;
}

QString ConstraintTeacherMinGapsBetweenRoomChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher minimum gaps between room changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Minimum gaps between room changes=%1").arg(this->minGapsBetweenRoomChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMinGapsBetweenRoomChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2]=-1;
			
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtRoomsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
				}
			}
		}
	/////////////
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int h2;
		for(h2=0; h2<r.nHoursPerDay; h2++)
			if(crtRoomsTimetable[d2][h2]!=-1)
				break;

		int crt_room=-1;
		if(h2<r.nHoursPerDay)
			crt_room=crtRoomsTimetable[d2][h2];
		
		int cnt_gaps=0;
		
		for(h2++; h2<r.nHoursPerDay; h2++){
			if(crtRoomsTimetable[d2][h2]!=-1){
				if(crtRoomsTimetable[d2][h2]==crt_room)
					cnt_gaps=0;
				else{
					if(cnt_gaps<this->minGapsBetweenRoomChanges){
						nbroken++;
					
						if(conflictsString!=nullptr){
							QString s=tr("Space constraint teacher min gaps between room changes broken for teacher=%1 on day %2")
								.arg(this->teacherName)
								.arg(r.daysOfTheWeek[d2]);
							s += ". ";
							s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
				
							dl.append(s);
							cl.append(weightPercentage/100*1);
					
							*conflictsString+=s+"\n";
						}
					}
					
					crt_room=crtRoomsTimetable[d2][h2];
					cnt_gaps=0;
				}
			}
			else
				cnt_gaps++;
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMinGapsBetweenRoomChanges::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMinGapsBetweenRoomChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		minGapsBetweenRoomChanges=r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMinGapsBetweenRoomChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMinGapsBetweenRoomChanges::ConstraintTeachersMinGapsBetweenRoomChanges()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_ROOM_CHANGES;
}

ConstraintTeachersMinGapsBetweenRoomChanges::ConstraintTeachersMinGapsBetweenRoomChanges(double wp, int mg)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MIN_GAPS_BETWEEN_ROOM_CHANGES;
	this->minGapsBetweenRoomChanges=mg;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMinGapsBetweenRoomChanges::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMinGapsBetweenRoomChanges>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Min_Gaps_Between_Room_Changes>"+CustomFETString::number(this->minGapsBetweenRoomChanges)+"</Min_Gaps_Between_Room_Changes>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMinGapsBetweenRoomChanges>\n";

	return s;
}

QString ConstraintTeachersMinGapsBetweenRoomChanges::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers min gaps between room changes"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("mG:%1", "mG means min gaps").arg(this->minGapsBetweenRoomChanges);

	return begin+s+end;
}

QString ConstraintTeachersMinGapsBetweenRoomChanges::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers minimum gaps between room changes"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Minimum gaps between room changes=%1").arg(this->minGapsBetweenRoomChanges);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMinGapsBetweenRoomChanges::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
				
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int h2;
			for(h2=0; h2<r.nHoursPerDay; h2++)
				if(crtRoomsTimetable[d2][h2]!=-1)
					break;

			int crt_room=-1;					
			if(h2<r.nHoursPerDay)
				crt_room=crtRoomsTimetable[d2][h2];
				
			int cnt_gaps=0;
			
			for(h2++; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crtRoomsTimetable[d2][h2]==crt_room)
						cnt_gaps=0;
					else{
						if(cnt_gaps<this->minGapsBetweenRoomChanges){
							nbroken++;
					
							if(conflictsString!=nullptr){
								QString s=tr("Space constraint teachers min gaps between room changes broken for teacher=%1 on day %2")
									.arg(r.internalTeachersList[tch]->name)
									.arg(r.daysOfTheWeek[d2]);
								s += ". ";
								s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100*1));
					
								dl.append(s);
								cl.append(weightPercentage/100*1);
						
								*conflictsString+=s+"\n";
							}
						}
					
						crt_room=crtRoomsTimetable[d2][h2];
						cnt_gaps=0;
					}
				}
				else
					cnt_gaps++;
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return true;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMinGapsBetweenRoomChanges::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::hasWrongDayOrHour(Rules& r)
{
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMinGapsBetweenRoomChanges::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(minGapsBetweenRoomChanges>r.nHoursPerDay)
		minGapsBetweenRoomChanges=r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMinGapsBetweenRoomChanges::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

ConstraintActivitiesOccupyMaxDifferentRooms::ConstraintActivitiesOccupyMaxDifferentRooms()
	: SpaceConstraint()
{
	this->type = CONSTRAINT_ACTIVITIES_OCCUPY_MAX_DIFFERENT_ROOMS;
}

ConstraintActivitiesOccupyMaxDifferentRooms::ConstraintActivitiesOccupyMaxDifferentRooms(double wp,
	const QList<int>& a_L, int max_different_rooms)
	: SpaceConstraint(wp)
{
	this->activitiesIds=a_L;
	this->maxDifferentRooms=max_different_rooms;
	
	this->type=CONSTRAINT_ACTIVITIES_OCCUPY_MAX_DIFFERENT_ROOMS;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::computeInternalStructure(QWidget* parent, Rules& r)
{
	this->_activitiesIndices.clear();
	
	for(int id : std::as_const(activitiesIds)){
		int index=r.activitiesHash.value(id, -1);
		//assert(index>=0);
		if(index>=0) //take care of inactive activities
			_activitiesIndices.append(index);
	}
			
	///////////////////////
	
	if(this->_activitiesIndices.count()<2){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong (refers to less than two activities). Please correct it:\n%1").arg(this->getDetailedDescription(r)));
		return false;
	}
	else{
		assert(this->_activitiesIndices.count()>=2);
		return true;
	}
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::hasInactiveActivities(Rules& r)
{
	//returns true if all or all but one activities are inactive
	
	int cnt=0;
	for(int aid : std::as_const(this->activitiesIds))
		if(r.inactiveActivities.contains(aid))
			cnt++;
			
	if(this->activitiesIds.count()>=2 && (cnt==this->activitiesIds.count() || cnt==this->activitiesIds.count()-1) )
		return true;
	else
		return false;
}

QString ConstraintActivitiesOccupyMaxDifferentRooms::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintActivitiesOccupyMaxDifferentRooms>\n";
	
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	
	s+=IL3+"<Number_of_Activities>"+QString::number(this->activitiesIds.count())+"</Number_of_Activities>\n";
	for(int aid : std::as_const(this->activitiesIds))
		s+=IL3+"<Activity_Id>"+CustomFETString::number(aid)+"</Activity_Id>\n";
	
	s+=IL3+"<Max_Number_of_Different_Rooms>"+CustomFETString::number(this->maxDifferentRooms)+"</Max_Number_of_Different_Rooms>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintActivitiesOccupyMaxDifferentRooms>\n";
	return s;
}

QString ConstraintActivitiesOccupyMaxDifferentRooms::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
		
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
		
	QString actids=QString("");
	for(int aid : std::as_const(this->activitiesIds))
		actids+=getActivityDescription(r, aid)+translatedCommaSpace();
	actids.chop(translatedCommaSpace().size());
		
	QString s=tr("Activities occupy max different rooms, WP:%1%, NA:%2, A: %3, MDR:%4", "Constraint description. WP means weight percentage, "
	 "NA means the number of activities, A means activities list, MDR means max different rooms")
	 .arg(CustomFETString::number(this->weightPercentage))
	 .arg(QString::number(this->activitiesIds.count()))
	 .arg(actids)
	 .arg(CustomFETString::number(this->maxDifferentRooms));
	
	return begin+s+end;
}

QString ConstraintActivitiesOccupyMaxDifferentRooms::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString actids=QString("");
	for(int aid : std::as_const(this->activitiesIds))
		actids+=CustomFETString::number(aid)+translatedCommaSpace();
	actids.chop(translatedCommaSpace().size());
		
	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Activities occupy max different rooms"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage)); s+="\n";
	s+=tr("Number of activities=%1").arg(QString::number(this->activitiesIds.count())); s+="\n";
	for(int id : std::as_const(this->activitiesIds)){
		s+=tr("Activity with id=%1 (%2)", "%1 is the id, %2 is the detailed description of the activity")
		 .arg(getActivityDescription(r, id))
		 .arg(getActivityDetailedDescription(r, id));
		s+="\n";
	}
	s+=tr("Maximum number of different rooms=%1").arg(CustomFETString::number(this->maxDifferentRooms)); s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}
	
	return richText?protect4(s):s;
}

double ConstraintActivitiesOccupyMaxDifferentRooms::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts

	int nbroken=0;
	
	QSet<int> usedRooms;
	
	for(int ai : std::as_const(this->_activitiesIndices)){
		if(c.rooms[ai]!=UNALLOCATED_SPACE && c.rooms[ai]!=UNSPECIFIED_ROOM)
			if(!usedRooms.contains(c.rooms[ai]))
				usedRooms.insert(c.rooms[ai]);
	}
	
	if(usedRooms.count() > this->maxDifferentRooms){
		nbroken=1;

		if(conflictsString!=nullptr){
			QString s=tr("Space constraint activities occupy max different rooms broken");
			s += QString(". ");
			s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(nbroken*weightPercentage/100));
	
			dl.append(s);
			cl.append(nbroken*weightPercentage/100);
		
			*conflictsString += s+"\n";
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return nbroken*weightPercentage/100;
}

void ConstraintActivitiesOccupyMaxDifferentRooms::removeUseless(Rules& r)
{
	QList<int> newActs;
	
	for(int aid : std::as_const(activitiesIds)){
		Activity* act=r.activitiesPointerHash.value(aid, nullptr);
		if(act!=nullptr)
		//if(validActs.contains(aid))
			newActs.append(aid);
	}
	
	activitiesIds=newActs;
	
	r.internalStructureComputed=false;
}

void ConstraintActivitiesOccupyMaxDifferentRooms::recomputeActivitiesSet()
{
	activitiesIdsSet=QSet<int>(activitiesIds.constBegin(), activitiesIds.constEnd());
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);

	return activitiesIdsSet.contains(aid);

	//return this->activitiesIds.contains(a->id);
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintActivitiesOccupyMaxDifferentRooms::categoryOfSpaceConstraint()
{
	return IS_ACTIVITY_SPACE_CONSTRAINT;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintActivitiesOccupyMaxDifferentRooms::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintActivitiesOccupyMaxDifferentRooms::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////

ConstraintActivitiesSameRoomIfConsecutive::ConstraintActivitiesSameRoomIfConsecutive()
	: SpaceConstraint()
{
	this->type = CONSTRAINT_ACTIVITIES_SAME_ROOM_IF_CONSECUTIVE;
}

ConstraintActivitiesSameRoomIfConsecutive::ConstraintActivitiesSameRoomIfConsecutive(double wp,
	const QList<int>& a_L)
	: SpaceConstraint(wp)
{
	this->activitiesIds=a_L;
	
	this->type=CONSTRAINT_ACTIVITIES_SAME_ROOM_IF_CONSECUTIVE;
}

bool ConstraintActivitiesSameRoomIfConsecutive::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this cares about inactive activities, also, so do not assert this->_actIndices.count()==this->actIds.count()
	_activitiesIndices.clear();
	for(int id : std::as_const(activitiesIds)){
		int i=r.activitiesHash.value(id, -1);
		if(i>=0)
			_activitiesIndices.append(i);
	}

	///////////////////////
	
	if(this->_activitiesIndices.count()<2){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET error in data"),
			tr("Following constraint is wrong (refers to less than two activities). Please correct it:\n%1").arg(this->getDetailedDescription(r)));
		return false;
	}
	else{
		assert(this->_activitiesIndices.count()>=2);
		return true;
	}
}

bool ConstraintActivitiesSameRoomIfConsecutive::hasInactiveActivities(Rules& r)
{
	//returns true if all or all but one activities are inactive
	
	int cnt=0;
	for(int aid : std::as_const(this->activitiesIds))
		if(r.inactiveActivities.contains(aid))
			cnt++;
			
	if(this->activitiesIds.count()>=2 && (cnt==this->activitiesIds.count() || cnt==this->activitiesIds.count()-1) )
		return true;
	else
		return false;
}

QString ConstraintActivitiesSameRoomIfConsecutive::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintActivitiesSameRoomIfConsecutive>\n";
	
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	
	s+=IL3+"<Number_of_Activities>"+QString::number(this->activitiesIds.count())+"</Number_of_Activities>\n";
	for(int aid : std::as_const(this->activitiesIds))
		s+=IL3+"<Activity_Id>"+CustomFETString::number(aid)+"</Activity_Id>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintActivitiesSameRoomIfConsecutive>\n";
	return s;
}

QString ConstraintActivitiesSameRoomIfConsecutive::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
		
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
		
	QString actids=QString("");
	for(int aid : std::as_const(this->activitiesIds))
		actids+=getActivityDescription(r, aid)+translatedCommaSpace();
	actids.chop(translatedCommaSpace().size());
		
	QString s=tr("Activities same room if consecutive, WP:%1%, NA:%2, A: %3", "Constraint description. WP means weight percentage, "
	 "NA means the number of activities, A means activities list")
	 .arg(CustomFETString::number(this->weightPercentage))
	 .arg(QString::number(this->activitiesIds.count()))
	 .arg(actids);
	
	return begin+s+end;
}

QString ConstraintActivitiesSameRoomIfConsecutive::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString actids=QString("");
	for(int aid : std::as_const(this->activitiesIds))
		actids+=CustomFETString::number(aid)+translatedCommaSpace();
	actids.chop(translatedCommaSpace().size());
		
	QString s=tr("Space constraint"); s+="\n";
	s+=tr("Activities same room if consecutive"); s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage)); s+="\n";
	s+=tr("Number of activities=%1").arg(QString::number(this->activitiesIds.count())); s+="\n";
	for(int id : std::as_const(this->activitiesIds)){
		s+=tr("Activity with id=%1 (%2)", "%1 is the id, %2 is the detailed description of the activity")
		 .arg(getActivityDescription(r, id))
		 .arg(getActivityDetailedDescription(r, id));
		s+="\n";
	}
	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}
	
	return richText?protect4(s):s;
}

double ConstraintActivitiesSameRoomIfConsecutive::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	//Calculates the number of conflicts

	int nbroken=0;
	
	for(int i=0; i<_activitiesIndices.count(); i++){
		int ai=_activitiesIndices.at(i);
		for(int j=i+1; j<_activitiesIndices.count(); j++){
			int ai2=_activitiesIndices.at(j);
			
			if(c.times[ai]!=UNALLOCATED_TIME && c.times[ai2]!=UNALLOCATED_TIME){
				int d=c.times[ai]%r.nDaysPerWeek;
				int h=c.times[ai]/r.nDaysPerWeek;
				int d2=c.times[ai2]%r.nDaysPerWeek;
				int h2=c.times[ai2]/r.nDaysPerWeek;
			
				if( (d==d2) && (h+r.internalActivitiesList[ai].duration==h2 || h2+r.internalActivitiesList[ai2].duration==h) )
					if(c.rooms[ai]!=UNALLOCATED_SPACE && c.rooms[ai]!=UNSPECIFIED_ROOM)
						if(c.rooms[ai2]!=UNALLOCATED_SPACE && c.rooms[ai2]!=UNSPECIFIED_ROOM)
							if(c.rooms[ai]!=c.rooms[ai2])
								nbroken++;
			}
		}
	}
	
	if(nbroken>0){
		if(conflictsString!=nullptr){
			QString s=tr("Space constraint activities same room if consecutive broken");
			s += QString(". ");
			s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(nbroken*weightPercentage/100));
	
			dl.append(s);
			cl.append(nbroken*weightPercentage/100);
		
			*conflictsString += s+"\n";
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return nbroken*weightPercentage/100;
}

void ConstraintActivitiesSameRoomIfConsecutive::removeUseless(Rules& r)
{
	QList<int> newActs;
	
	for(int aid : std::as_const(activitiesIds)){
		Activity* act=r.activitiesPointerHash.value(aid, nullptr);
		if(act!=nullptr)
		//if(validActs.contains(aid))
			newActs.append(aid);
	}
	
	activitiesIds=newActs;

	r.internalStructureComputed=false;
}

void ConstraintActivitiesSameRoomIfConsecutive::recomputeActivitiesSet()
{
	activitiesIdsSet=QSet<int>(activitiesIds.constBegin(), activitiesIds.constEnd());
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);

	return activitiesIdsSet.contains(aid);

	//return this->activitiesIds.contains(a->id);
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintActivitiesSameRoomIfConsecutive::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintActivitiesSameRoomIfConsecutive::categoryOfSpaceConstraint()
{
	return IS_ACTIVITY_SPACE_CONSTRAINT;
}

bool ConstraintActivitiesSameRoomIfConsecutive::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

bool ConstraintActivitiesSameRoomIfConsecutive::canRepairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);

	return true;
}

bool ConstraintActivitiesSameRoomIfConsecutive::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0); //should check hasWrongDayOrHour, firstly

	return true;
}

void ConstraintActivitiesSameRoomIfConsecutive::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxRoomChangesPerRealDay::ConstraintStudentsMaxRoomChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_REAL_DAY;
}

ConstraintStudentsMaxRoomChangesPerRealDay::ConstraintStudentsMaxRoomChangesPerRealDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_REAL_DAY;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintStudentsMaxRoomChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxRoomChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxRoomChangesPerRealDay>\n";

	return s;
}

QString ConstraintStudentsMaxRoomChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max room changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxRoomChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum room changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxRoomChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[2*d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[2*d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[2*d2][h2];
					}
				}
			}
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[2*d2+1][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[2*d2+1][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[2*d2+1][h2];
					}
				}
			}

			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max room changes per real day broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxRoomChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxRoomChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxRoomChangesPerRealDay::ConstraintStudentsSetMaxRoomChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_REAL_DAY;
}

ConstraintStudentsSetMaxRoomChangesPerRealDay::ConstraintStudentsSetMaxRoomChangesPerRealDay(double wp, const QString& st, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_REAL_DAY;
	this->studentsName=st;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	this->iSubgroupsList.clear();

	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);

	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max room changes per real day is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}

	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);

	/*if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintStudentsSetMaxRoomChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxRoomChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxRoomChangesPerRealDay>\n";

	return s;
}

QString ConstraintStudentsSetMaxRoomChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max room changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxRoomChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum room changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxRoomChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[2*d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[2*d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[2*d2][h2];
					}
				}
			}
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[2*d2+1][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[2*d2+1][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[2*d2+1][h2];
					}
				}
			}

			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max room changes per real day broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxRoomChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxRoomChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxRoomChangesPerRealDay::ConstraintTeacherMaxRoomChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_REAL_DAY;
}

ConstraintTeacherMaxRoomChangesPerRealDay::ConstraintTeacherMaxRoomChangesPerRealDay(double wp, const QString& tc, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_REAL_DAY;
	this->teacherName=tc;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);

	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max room changes per real day is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintTeacherMaxRoomChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxRoomChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxRoomChangesPerRealDay>\n";

	return s;
}

QString ConstraintTeacherMaxRoomChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max room changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxRoomChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum room changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxRoomChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int tch=this->teacher_ID;

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2]=-1;

	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;

			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtRoomsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
				}
			}
		}
	/////////////

	for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
		int crt_room=-1;
		int n_changes=0;
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtRoomsTimetable[2*d2][h2]!=-1){
				if(crt_room!=crtRoomsTimetable[2*d2][h2]){
					if(crt_room!=-1)
						n_changes++;
					crt_room=crtRoomsTimetable[2*d2][h2];
				}
			}
		}
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtRoomsTimetable[2*d2+1][h2]!=-1){
				if(crt_room!=crtRoomsTimetable[2*d2+1][h2]){
					if(crt_room!=-1)
						n_changes++;
					crt_room=crtRoomsTimetable[2*d2+1][h2];
				}
			}
		}

		if(n_changes>this->maxRoomChangesPerDay){
			nbroken+=-this->maxRoomChangesPerDay+n_changes;

			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max room changes per real day broken for teacher=%1 on real day number %2")
					.arg(this->teacherName)
					.arg(d2);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

				dl.append(s);
				cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

				*conflictsString+=s+"\n";
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxRoomChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxRoomChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxRoomChangesPerRealDay::ConstraintTeachersMaxRoomChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_REAL_DAY;
}

ConstraintTeachersMaxRoomChangesPerRealDay::ConstraintTeachersMaxRoomChangesPerRealDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_REAL_DAY;
	this->maxRoomChangesPerDay=mc;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintTeachersMaxRoomChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxRoomChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxRoomChangesPerRealDay>\n";

	return s;
}

QString ConstraintTeachersMaxRoomChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max room changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxRoomChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum room changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxRoomChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[2*d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[2*d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[2*d2][h2];
					}
				}
			}
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtRoomsTimetable[2*d2+1][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[2*d2+1][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[2*d2+1][h2];
					}
				}
			}

			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max room changes per real day broken for teacher=%1 on real day number %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxRoomChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxRoomChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxBuildingChangesPerRealDay::ConstraintStudentsMaxBuildingChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_REAL_DAY;
}

ConstraintStudentsMaxBuildingChangesPerRealDay::ConstraintStudentsMaxBuildingChangesPerRealDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_REAL_DAY;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintStudentsMaxBuildingChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxBuildingChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxBuildingChangesPerRealDay>\n";

	return s;
}

QString ConstraintStudentsMaxBuildingChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max building changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxBuildingChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum building changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxBuildingChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[2*d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[2*d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[2*d2][h2];
					}
				}
			}
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[2*d2+1][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[2*d2+1][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[2*d2+1][h2];
					}
				}
			}

			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max building changes per real day broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxBuildingChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxBuildingChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxBuildingChangesPerRealDay::ConstraintStudentsSetMaxBuildingChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_REAL_DAY;
}

ConstraintStudentsSetMaxBuildingChangesPerRealDay::ConstraintStudentsSetMaxBuildingChangesPerRealDay(double wp, const QString& st, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_REAL_DAY;
	this->studentsName=st;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	this->iSubgroupsList.clear();

	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);

	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max building changes per real day is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}

	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);

	/*if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintStudentsSetMaxBuildingChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxBuildingChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxBuildingChangesPerRealDay>\n";

	return s;
}

QString ConstraintStudentsSetMaxBuildingChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max building changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxBuildingChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum building changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxBuildingChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[2*d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[2*d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[2*d2][h2];
					}
				}
			}
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[2*d2+1][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[2*d2+1][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[2*d2+1][h2];
					}
				}
			}

			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max building changes per real day broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxBuildingChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxBuildingChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxBuildingChangesPerRealDay::ConstraintTeacherMaxBuildingChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_REAL_DAY;
}

ConstraintTeacherMaxBuildingChangesPerRealDay::ConstraintTeacherMaxBuildingChangesPerRealDay(double wp, const QString& tc, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_REAL_DAY;
	this->teacherName=tc;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);

	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max building changes per real day is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));

		return false;
	}

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintTeacherMaxBuildingChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxBuildingChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxBuildingChangesPerRealDay>\n";

	return s;
}

QString ConstraintTeacherMaxBuildingChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max building changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxBuildingChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum building changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxBuildingChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int tch=this->teacher_ID;

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtBuildingsTimetable[d2][h2]=-1;

	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;

			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtBuildingsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
				}
			}
		}
	/////////////

	for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
		int crt_building=-1;
		int n_changes=0;
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtBuildingsTimetable[2*d2][h2]!=-1){
				if(crt_building!=crtBuildingsTimetable[2*d2][h2]){
					if(crt_building!=-1)
						n_changes++;
					crt_building=crtBuildingsTimetable[2*d2][h2];
				}
			}
		}
		for(int h2=0; h2<r.nHoursPerDay; h2++){
			if(crtBuildingsTimetable[2*d2+1][h2]!=-1){
				if(crt_building!=crtBuildingsTimetable[2*d2+1][h2]){
					if(crt_building!=-1)
						n_changes++;
					crt_building=crtBuildingsTimetable[2*d2+1][h2];
				}
			}
		}

		if(n_changes>this->maxBuildingChangesPerDay){
			nbroken+=-this->maxBuildingChangesPerDay+n_changes;

			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max building changes per real day broken for teacher=%1 on real day number %2")
					.arg(this->teacherName)
					.arg(d2);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

				dl.append(s);
				cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

				*conflictsString+=s+"\n";
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxBuildingChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxBuildingChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxBuildingChangesPerRealDay::ConstraintTeachersMaxBuildingChangesPerRealDay()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_REAL_DAY;
}

ConstraintTeachersMaxBuildingChangesPerRealDay::ConstraintTeachersMaxBuildingChangesPerRealDay(double wp, int mc)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_REAL_DAY;
	this->maxBuildingChangesPerDay=mc;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

QString ConstraintTeachersMaxBuildingChangesPerRealDay::getXmlDescription(Rules& r){
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxBuildingChangesPerRealDay>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxBuildingChangesPerRealDay>\n";

	return s;
}

QString ConstraintTeachersMaxBuildingChangesPerRealDay::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max building changes per real day"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxBuildingChangesPerRealDay::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum building changes per real day"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxBuildingChangesPerRealDay::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////

		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[2*d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[2*d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[2*d2][h2];
					}
				}
			}
			for(int h2=0; h2<r.nHoursPerDay; h2++){
				if(crtBuildingsTimetable[2*d2+1][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[2*d2+1][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[2*d2+1][h2];
					}
				}
			}

			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max building changes per real day broken for teacher=%1 on real day number %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxBuildingChangesPerRealDay::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::hasWrongDayOrHour(Rules& r)
{
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDay::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxBuildingChangesPerRealDay::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::ConstraintStudentsSetMaxBuildingChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::ConstraintStudentsSetMaxBuildingChangesPerDayInInterval(double wp, const QString& st, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
	this->studentsName=st;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max building changes per day in hourly interval is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxBuildingChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxBuildingChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max building changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum building changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
	
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max building changes per day in hourly interval broken for students=%1 on day %2")
						.arg(this->studentsName)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxBuildingChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxBuildingChangesPerDayInInterval::ConstraintStudentsMaxBuildingChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintStudentsMaxBuildingChangesPerDayInInterval::ConstraintStudentsMaxBuildingChangesPerDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
	
	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxBuildingChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxBuildingChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxBuildingChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintStudentsMaxBuildingChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max building changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxBuildingChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum building changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxBuildingChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
	
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max building changes per day in hourly interval broken for subgroup=%1 on day %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxBuildingChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxBuildingChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxBuildingChangesPerDayInInterval::ConstraintTeacherMaxBuildingChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintTeacherMaxBuildingChangesPerDayInInterval::ConstraintTeacherMaxBuildingChangesPerDayInInterval(double wp, const QString& tc, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
	this->teacherName=tc;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max building changes per day in hourly interval is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxBuildingChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxBuildingChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxBuildingChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintTeacherMaxBuildingChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max building changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxBuildingChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum building changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxBuildingChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int tch=this->teacher_ID;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtBuildingsTimetable[d2][h2]=-1;
	
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtBuildingsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
				}
			}
		}
	/////////////
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int crt_building=-1;
		int n_changes=0;
		for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
			if(crtBuildingsTimetable[d2][h2]!=-1){
				if(crt_building!=crtBuildingsTimetable[d2][h2]){
					if(crt_building!=-1)
						n_changes++;
					crt_building=crtBuildingsTimetable[d2][h2];
				}
			}
		}
		
		if(n_changes>this->maxBuildingChangesPerDay){
			nbroken+=-this->maxBuildingChangesPerDay+n_changes;
	
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max building changes per day in hourly interval broken for teacher=%1 on day %2")
					.arg(this->teacherName)
					.arg(r.daysOfTheWeek[d2]);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxBuildingChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxBuildingChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxBuildingChangesPerDayInInterval::ConstraintTeachersMaxBuildingChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintTeachersMaxBuildingChangesPerDayInInterval::ConstraintTeachersMaxBuildingChangesPerDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_DAY_IN_INTERVAL;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxBuildingChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxBuildingChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxBuildingChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintTeachersMaxBuildingChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max building changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxBuildingChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum building changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxBuildingChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
		
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
				if(crtBuildingsTimetable[d2][h2]!=-1){
					if(crt_building!=crtBuildingsTimetable[d2][h2]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;
			
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max building changes per day in hourly interval broken for teacher=%1 on day %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxBuildingChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>r.nHoursPerDay)
		maxBuildingChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxBuildingChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval(double wp, const QString& st, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->studentsName=st;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max building changes per real day in hourly interval is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max building changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum building changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=intervalStart; h2<intervalEnd; h2++){
				int d3=2*d2+h2/r.nHoursPerDay;
				int h3=h2%r.nHoursPerDay;

				if(crtBuildingsTimetable[d3][h3]!=-1){
					if(crt_building!=crtBuildingsTimetable[d3][h3]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d3][h3];
					}
				}
			}

			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max building changes per real day in hourly interval broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxBuildingChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::ConstraintStudentsMaxBuildingChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::ConstraintStudentsMaxBuildingChangesPerRealDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxBuildingChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxBuildingChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max building changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum building changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=intervalStart; h2<intervalEnd; h2++){
				int d3=2*d2+h2/r.nHoursPerDay;
				int h3=h2%r.nHoursPerDay;

				if(crtBuildingsTimetable[d3][h3]!=-1){
					if(crt_building!=crtBuildingsTimetable[d3][h3]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d3][h3];
					}
				}
			}

			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max building changes per real day in hourly interval broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return true;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxBuildingChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::ConstraintTeacherMaxBuildingChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::ConstraintTeacherMaxBuildingChangesPerRealDayInInterval(double wp, const QString& tc, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->teacherName=tc;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max building changes per real day in hourly interval is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxBuildingChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxBuildingChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max building changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum building changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtBuildingsTimetable[d2][h2]=-1;

	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;

			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtBuildingsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
				}
			}
		}
	/////////////
	for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
		int crt_building=-1;
		int n_changes=0;
		for(int h2=intervalStart; h2<intervalEnd; h2++){
			int d3=2*d2+h2/r.nHoursPerDay;
			int h3=h2%r.nHoursPerDay;

			if(crtBuildingsTimetable[d3][h3]!=-1){
				if(crt_building!=crtBuildingsTimetable[d3][h3]){
					if(crt_building!=-1)
						n_changes++;
					crt_building=crtBuildingsTimetable[d3][h3];
				}
			}
		}

		if(n_changes>this->maxBuildingChangesPerDay){
			nbroken+=-this->maxBuildingChangesPerDay+n_changes;

			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max building changes per real day in hourly interval broken for teacher=%1 on real day number %2")
					.arg(this->teacherName)
					.arg(d2);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

				dl.append(s);
				cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

				*conflictsString+=s+"\n";
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxBuildingChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::ConstraintTeachersMaxBuildingChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::ConstraintTeachersMaxBuildingChangesPerRealDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_BUILDING_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->maxBuildingChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxBuildingChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Building_Changes_Per_Day>"+CustomFETString::number(this->maxBuildingChangesPerDay)+"</Max_Building_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxBuildingChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max building changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxBuildingChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum building changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum building changes per day=%1").arg(this->maxBuildingChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtBuildingsTimetable;
	crtBuildingsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtBuildingsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtBuildingsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtBuildingsTimetable[d2][h2+dur]=r.internalRoomsList[c.rooms[ai]]->buildingIndex;
					}
				}
			}
		/////////////
		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_building=-1;
			int n_changes=0;
			for(int h2=intervalStart; h2<intervalEnd; h2++){
				int d3=2*d2+h2/r.nHoursPerDay;
				int h3=h2%r.nHoursPerDay;

				if(crtBuildingsTimetable[d3][h3]!=-1){
					if(crt_building!=crtBuildingsTimetable[d3][h3]){
						if(crt_building!=-1)
							n_changes++;
						crt_building=crtBuildingsTimetable[d3][h3];
					}
				}
			}

			if(n_changes>this->maxBuildingChangesPerDay){
				nbroken+=-this->maxBuildingChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max building changes per real day in hourly interval broken for teacher=%1 on real day number %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxBuildingChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return true;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxBuildingChangesPerDay>2*r.nHoursPerDay)
		maxBuildingChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxBuildingChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxRoomChangesPerDayInInterval::ConstraintStudentsSetMaxRoomChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintStudentsSetMaxRoomChangesPerDayInInterval::ConstraintStudentsSetMaxRoomChangesPerDayInInterval(double wp, const QString& st, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
	this->studentsName=st;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max room changes per day in hourly interval is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxRoomChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxRoomChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxRoomChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintStudentsSetMaxRoomChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max room changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxRoomChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum room changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxRoomChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
	
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max room changes per day in hourly interval broken for students=%1 on day %2")
						.arg(this->studentsName)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxRoomChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxRoomChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxRoomChangesPerDayInInterval::ConstraintStudentsMaxRoomChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintStudentsMaxRoomChangesPerDayInInterval::ConstraintStudentsMaxRoomChangesPerDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);
	
	return true;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxRoomChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxRoomChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxRoomChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintStudentsMaxRoomChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max room changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxRoomChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum room changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxRoomChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sts=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(sts->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
	
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;
		
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max room changes per day in hourly interval broken for subgroup=%1 on day %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxRoomChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxRoomChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxRoomChangesPerDayInInterval::ConstraintTeacherMaxRoomChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintTeacherMaxRoomChangesPerDayInInterval::ConstraintTeacherMaxRoomChangesPerDayInInterval(double wp, const QString& tc, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
	this->teacherName=tc;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max room changes per day in hourly interval is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxRoomChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxRoomChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxRoomChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintTeacherMaxRoomChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max room changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxRoomChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum room changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxRoomChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int tch=this->teacher_ID;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2]=-1;
	
	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;
			
			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtRoomsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
				}
			}
		}
	/////////////
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++){
		int crt_room=-1;
		int n_changes=0;
		for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
			if(crtRoomsTimetable[d2][h2]!=-1){
				if(crt_room!=crtRoomsTimetable[d2][h2]){
					if(crt_room!=-1)
						n_changes++;
					crt_room=crtRoomsTimetable[d2][h2];
				}
			}
		}
		
		if(n_changes>this->maxRoomChangesPerDay){
			nbroken+=-this->maxRoomChangesPerDay+n_changes;
	
			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max room changes per day in hourly interval broken for teacher=%1 on day %2")
					.arg(this->teacherName)
					.arg(r.daysOfTheWeek[d2]);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
				
				dl.append(s);
				cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
			
				*conflictsString+=s+"\n";
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxRoomChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxRoomChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxRoomChangesPerDayInInterval::ConstraintTeachersMaxRoomChangesPerDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
}

ConstraintTeachersMaxRoomChangesPerDayInInterval::ConstraintTeachersMaxRoomChangesPerDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_DAY_IN_INTERVAL;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxRoomChangesPerDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxRoomChangesPerDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	if(this->intervalEnd < r.nHoursPerDay){
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxRoomChangesPerDayInInterval>\n";

	return s;
}

QString ConstraintTeachersMaxRoomChangesPerDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max room changes per day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("ISH:%1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalStart]);s+=translatedCommaSpace();
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("IEH:%1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(tr("End of the day"));
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxRoomChangesPerDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum room changes per day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Interval start hour=%1").arg(r.hoursOfTheDay[this->intervalStart]);s+="\n";
	if(this->intervalEnd<r.nHoursPerDay)
		s+=tr("Interval end hour=%1").arg(r.hoursOfTheDay[this->intervalEnd]);
	else
		s+=tr("Interval end hour=%1").arg(tr("End of the day"));
	s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxRoomChangesPerDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;
		
		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
		
		for(int d2=0; d2<r.nDaysPerWeek; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=this->intervalStart; h2<this->intervalEnd; h2++){
				if(crtRoomsTimetable[d2][h2]!=-1){
					if(crt_room!=crtRoomsTimetable[d2][h2]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d2][h2];
					}
				}
			}
			
			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;
			
				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max room changes per day in hourly interval broken for teacher=%1 on day %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(r.daysOfTheWeek[d2]);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));
					
					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));
				
					*conflictsString+=s+"\n";
				}
			}
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return true;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxRoomChangesPerDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=r.nHoursPerDay)
		return true;
	if(intervalEnd>r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<r.nHoursPerDay && intervalEnd<=r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>r.nHoursPerDay)
		maxRoomChangesPerDay=r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxRoomChangesPerDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval(double wp, const QString& st, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_SET_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->studentsName=st;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//StudentsSet* ss=r.searchAugmentedStudentsSet(this->studentsName);
	StudentsSet* ss=r.studentsHash.value(studentsName, nullptr);
	
	if(ss==nullptr){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint students set max room changes per real day in hourly interval is wrong because it refers to nonexistent students set."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	populateInternalSubgroupsList(r, ss, this->iSubgroupsList);
	/*this->iSubgroupsList.clear();
	if(ss->type==STUDENTS_SUBGROUP){
		int tmp;
		tmp=((StudentsSubgroup*)ss)->indexInInternalSubgroupsList;
		assert(tmp>=0);
		assert(tmp<r.nInternalSubgroups);
		this->iSubgroupsList.append(tmp);
	}
	else if(ss->type==STUDENTS_GROUP){
		StudentsGroup* stg=(StudentsGroup*)ss;
		for(int i=0; i<stg->subgroupsList.size(); i++){
			StudentsSubgroup* sts=stg->subgroupsList[i];
			int tmp;
			tmp=sts->indexInInternalSubgroupsList;
			assert(tmp>=0);
			assert(tmp<r.nInternalSubgroups);
			this->iSubgroupsList.append(tmp);
		}
	}
	else if(ss->type==STUDENTS_YEAR){
		StudentsYear* sty=(StudentsYear*)ss;
		for(int i=0; i<sty->groupsList.size(); i++){
			StudentsGroup* stg=sty->groupsList[i];
			for(int j=0; j<stg->subgroupsList.size(); j++){
				StudentsSubgroup* sts=stg->subgroupsList[j];
				int tmp;
				tmp=sts->indexInInternalSubgroupsList;
				assert(tmp>=0);
				assert(tmp<r.nInternalSubgroups);
				this->iSubgroupsList.append(tmp);
			}
		}
	}
	else
		assert(0);*/

	return true;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Students>"+protect(this->studentsName)+"</Students>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students set max room changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("St:%1", "St means students").arg(this->studentsName);s+=translatedCommaSpace();

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students set maximum room changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Students=%1").arg(this->studentsName);s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg : std::as_const(this->iSubgroupsList)){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=intervalStart; h2<intervalEnd; h2++){
				int d3=2*d2+h2/r.nHoursPerDay;
				int h3=h2%r.nHoursPerDay;

				if(crtRoomsTimetable[d3][h3]!=-1){
					if(crt_room!=crtRoomsTimetable[d3][h3]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d3][h3];
					}
				}
			}

			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students set max room changes per real day in hourly interval broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	return r.setsShareStudents(s, this->studentsName);
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsSetMaxRoomChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintStudentsMaxRoomChangesPerRealDayInInterval::ConstraintStudentsMaxRoomChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintStudentsMaxRoomChangesPerRealDayInInterval::ConstraintStudentsMaxRoomChangesPerRealDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_STUDENTS_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintStudentsMaxRoomChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintStudentsMaxRoomChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintStudentsMaxRoomChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintStudentsMaxRoomChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Students max room changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintStudentsMaxRoomChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Students maximum room changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintStudentsMaxRoomChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int sbg=0; sbg<r.nInternalSubgroups; sbg++){
		//Better, less memory
		StudentsSubgroup* sbgpointer=r.internalSubgroupsList[sbg];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(sbgpointer->activitiesForSubgroup))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=intervalStart; h2<intervalEnd; h2++){
				int d3=2*d2+h2/r.nHoursPerDay;
				int h3=h2%r.nHoursPerDay;

				if(crtRoomsTimetable[d3][h3]!=-1){
					if(crt_room!=crtRoomsTimetable[d3][h3]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d3][h3];
					}
				}
			}

			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint students max room changes per real day in hourly interval broken for subgroup=%1 on real day number %2")
						.arg(r.internalSubgroupsList[sbg]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return true;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintStudentsMaxRoomChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_STUDENTS_SPACE_CONSTRAINT;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintStudentsMaxRoomChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintStudentsMaxRoomChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxRoomChangesPerRealDayInInterval::ConstraintTeacherMaxRoomChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintTeacherMaxRoomChangesPerRealDayInInterval::ConstraintTeacherMaxRoomChangesPerRealDayInInterval(double wp, const QString& tc, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHER_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->teacherName=tc;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->teacher_ID=r.searchTeacher(this->teacherName);
	teacher_ID=r.teachersHash.value(teacherName, -1);
	
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max room changes per real day in hourly interval is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxRoomChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxRoomChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxRoomChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintTeacherMaxRoomChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teacher max room changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	s+=tr("T:%1", "T means teacher").arg(this->teacherName);s+=translatedCommaSpace();

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeacherMaxRoomChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teacher maximum room changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeacherMaxRoomChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	
	int tch=this->teacher_ID;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);

	//Better, less memory
	Teacher* tchpointer=r.internalTeachersList[tch];
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetable[d2][h2]=-1;

	for(int ai : std::as_const(tchpointer->activitiesForTeacher))
		if(c.times[ai]!=UNALLOCATED_TIME){
			int d2=c.times[ai]%r.nDaysPerWeek;
			int h2=c.times[ai]/r.nDaysPerWeek;

			for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
				assert(h2+dur<r.nHoursPerDay);
				assert(crtRoomsTimetable[d2][h2+dur]==-1);
				if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
					assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
					crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
				}
			}
		}
	/////////////
	for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
		int crt_room=-1;
		int n_changes=0;
		for(int h2=intervalStart; h2<intervalEnd; h2++){
			int d3=2*d2+h2/r.nHoursPerDay;
			int h3=h2%r.nHoursPerDay;

			if(crtRoomsTimetable[d3][h3]!=-1){
				if(crt_room!=crtRoomsTimetable[d3][h3]){
					if(crt_room!=-1)
						n_changes++;
					crt_room=crtRoomsTimetable[d3][h3];
				}
			}
		}

		if(n_changes>this->maxRoomChangesPerDay){
			nbroken+=-this->maxRoomChangesPerDay+n_changes;

			if(conflictsString!=nullptr){
				QString s=tr("Space constraint teacher max room changes per real day in hourly interval broken for teacher=%1 on real day number %2")
					.arg(this->teacherName)
					.arg(d2);
				s += ". ";
				s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

				dl.append(s);
				cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

				*conflictsString+=s+"\n";
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	return this->teacherName==t;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxRoomChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeacherMaxRoomChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeacherMaxRoomChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeachersMaxRoomChangesPerRealDayInInterval::ConstraintTeachersMaxRoomChangesPerRealDayInInterval()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
}

ConstraintTeachersMaxRoomChangesPerRealDayInInterval::ConstraintTeachersMaxRoomChangesPerRealDayInInterval(double wp, int mc, int is, int ie)
	: SpaceConstraint(wp)
{
	this->type=CONSTRAINT_TEACHERS_MAX_ROOM_CHANGES_PER_REAL_DAY_IN_INTERVAL;
	this->maxRoomChangesPerDay=mc;
	
	this->intervalStart=is;
	this->intervalEnd=ie;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeachersMaxRoomChangesPerRealDayInInterval::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeachersMaxRoomChangesPerRealDayInInterval>\n";

	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	
	if(this->intervalStart<r.nHoursPerDay){
		s+=IL3+"<Interval_Start_Day>Morning</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart])+"</Interval_Start_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_Start_Day>Afternoon</Interval_Start_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_Start_Hour>"+protect(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay])+"</Interval_Start_Hour>\n";
	}

	if(this->intervalEnd<r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Morning</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd])+"</Interval_End_Hour>\n";
	}
	else if(this->intervalEnd<2*r.nHoursPerDay){
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour>"+protect(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay])+"</Interval_End_Hour>\n";
	}
	else{
		s+=IL3+"<Interval_End_Day>Afternoon</Interval_End_Day>\n";
		s+=IL3+"<!-- Morning or Afternoon -->\n";
		s+=IL3+"<Interval_End_Hour></Interval_End_Hour>\n";
		s+=IL3+"<!-- Interval_End_Hour void means the end of the day (which has no name) -->\n";
	}

	s+=IL3+"<Max_Room_Changes_Per_Day>"+CustomFETString::number(this->maxRoomChangesPerDay)+"</Max_Room_Changes_Per_Day>\n";
	
	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeachersMaxRoomChangesPerRealDayInInterval>\n";

	return s;
}

QString ConstraintTeachersMaxRoomChangesPerRealDayInInterval::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Teachers max room changes per real day in hourly interval"); s+=translatedCommaSpace();

	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	
	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("ISH: %1", "Abbreviation for interval start hour. Please use different abbreviations for interval start hour and interval end hour.").arg(sh);
	s+=translatedCommaSpace();

	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("M %1", "M means morning. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the morning.").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("A %1", "A means afternoon. Please use different abbreviations for Morning and Afternoon. %1 is an hour of the afternoon.").arg(tr("End of the day"));
	s+=tr("IEH: %1", "Abbreviation for interval end hour. Please use different abbreviations for interval start hour and interval end hour.").arg(eh);
	s+=translatedCommaSpace();

	s+=tr("MC:%1", "MC means max changes").arg(this->maxRoomChangesPerDay);

	return begin+s+end;
}

QString ConstraintTeachersMaxRoomChangesPerRealDayInInterval::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint"); s+="\n";

	s+=tr("Teachers maximum room changes per real day in hourly interval"); s+="\n";

	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	QString sh;
	if(this->intervalStart<r.nHoursPerDay)
		sh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalStart]);
	else
		sh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalStart-r.nHoursPerDay]);
	s+=tr("Interval start hour=%1").arg(sh);s+="\n";
	
	QString eh;
	if(this->intervalEnd<r.nHoursPerDay)
		eh=tr("Morning %1", "%1 is an hour of the morning").arg(r.hoursOfTheDay[this->intervalEnd]);
	else if(this->intervalEnd<2*r.nHoursPerDay)
		eh=tr("Afternoon %1", "%1 is an hour of the afternoon").arg(r.hoursOfTheDay[this->intervalEnd-r.nHoursPerDay]);
	else
		eh=tr("End of the real day");
	s+=tr("Interval end hour=%1").arg(eh);s+="\n";

	s+=tr("Maximum room changes per day=%1").arg(this->maxRoomChangesPerDay);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintTeachersMaxRoomChangesPerRealDayInInterval::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetable;
	crtRoomsTimetable.resize(r.nDaysPerWeek, r.nHoursPerDay);
	for(int tch=0; tch<r.nInternalTeachers; tch++){
		//Better, less memory
		Teacher* tchpointer=r.internalTeachersList[tch];
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetable[d2][h2]=-1;

		for(int ai : std::as_const(tchpointer->activitiesForTeacher))
			if(c.times[ai]!=UNALLOCATED_TIME){
				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;

				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetable[d2][h2+dur]==-1);
					if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
						assert(c.rooms[ai]>=0 && c.rooms[ai]<r.nInternalRooms);
						crtRoomsTimetable[d2][h2+dur]=c.rooms[ai];
					}
				}
			}
		/////////////
		for(int d2=0; d2<r.nDaysPerWeek/2; d2++){
			int crt_room=-1;
			int n_changes=0;
			for(int h2=intervalStart; h2<intervalEnd; h2++){
				int d3=2*d2+h2/r.nHoursPerDay;
				int h3=h2%r.nHoursPerDay;

				if(crtRoomsTimetable[d3][h3]!=-1){
					if(crt_room!=crtRoomsTimetable[d3][h3]){
						if(crt_room!=-1)
							n_changes++;
						crt_room=crtRoomsTimetable[d3][h3];
					}
				}
			}

			if(n_changes>this->maxRoomChangesPerDay){
				nbroken+=-this->maxRoomChangesPerDay+n_changes;

				if(conflictsString!=nullptr){
					QString s=tr("Space constraint teachers max room changes per real day in hourly interval broken for teacher=%1 on real day number %2")
						.arg(r.internalTeachersList[tch]->name)
						.arg(d2);
					s += ". ";
					s += tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100* (-maxRoomChangesPerDay+n_changes)));

					dl.append(s);
					cl.append(weightPercentage/100* (-maxRoomChangesPerDay+n_changes));

					*conflictsString+=s+"\n";
				}
			}
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return true;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeachersMaxRoomChangesPerRealDayInInterval::categoryOfSpaceConstraint()
{
	return IS_TEACHER_SPACE_CONSTRAINT;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::hasWrongDayOrHour(Rules& r)
{
	if(intervalStart>=2*r.nHoursPerDay)
		return true;
	if(intervalEnd>2*r.nHoursPerDay)
		return true;
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	if(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintTeachersMaxRoomChangesPerRealDayInInterval::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(intervalStart<2*r.nHoursPerDay && intervalEnd<=2*r.nHoursPerDay);
	
	if(maxRoomChangesPerDay>2*r.nHoursPerDay)
		maxRoomChangesPerDay=2*r.nHoursPerDay;

	return true;
}

void ConstraintTeachersMaxRoomChangesPerRealDayInInterval::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomMaxActivityTagsPerDayFromSet::ConstraintRoomMaxActivityTagsPerDayFromSet()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET;
}

ConstraintRoomMaxActivityTagsPerDayFromSet::ConstraintRoomMaxActivityTagsPerDayFromSet(double wp, const QString& rn, int mtg, const QList<QString>& tgl)
	 : SpaceConstraint(wp)
{
	this->room = rn;
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET;
	
	this->maxTags=mtg;
	this->tagsList=tgl;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room max activity tags per day from a set is wrong because it refers to a nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	internalTagsSet.clear();
	for(const QString& at : std::as_const(tagsList)){
		int tgi=r.activityTagsHash.value(at, -1);
		
		if(tgi==-1){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Activity tag %1 is not existing in the following constraint. Please edit or remove the constraint. Constraint is:\n%2").arg(at).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		
		assert(tgi>=0);
		internalTagsSet.insert(tgi);
	}
	
	return true;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomMaxActivityTagsPerDayFromSet::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomMaxActivityTagsPerDayFromSet>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Number_of_Activity_Tags>"+QString::number(tagsList.count())+"</Number_of_Activity_Tags>\n";
	for(const QString& atn : std::as_const(tagsList))
		s+=IL3+"<Activity_Tag>"+protect(atn)+"</Activity_Tag>\n";
	s+=IL3+"<Maximum_Allowed_Activity_Tags>"+QString::number(maxTags)+"</Maximum_Allowed_Activity_Tags>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomMaxActivityTagsPerDayFromSet>\n";
	return s;
}

QString ConstraintRoomMaxActivityTagsPerDayFromSet::getDescription(Rules& r){
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Room max activity tags per day from a set");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();
	s+=tr("SAT:%1", "Set of activity tags").arg(tagsList.join(translatedCommaSpace()));s+=translatedCommaSpace();
	s+=tr("MT:%1", "Max number of tags").arg(maxTags);

	return begin+s+end;
}

QString ConstraintRoomMaxActivityTagsPerDayFromSet::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("A room must respect a maximum number of activity tags per day from a set");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Room=%1").arg(this->room);s+="\n";

	s+=tr("Set of activity tags=%1").arg(tagsList.join(translatedCommaSpace()));s+="\n";
	s+=tr("Maximum number of activity tags=%1").arg(maxTags);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomMaxActivityTagsPerDayFromSet::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetableActivityTag;
	crtRoomsTimetableActivityTag.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetableActivityTag[d2][h2]=-1;

	for(int ai=0; ai<r.nInternalActivities; ai++){
		if(c.times[ai]!=UNALLOCATED_TIME){
			//if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
			if(c.rooms[ai]==this->room_ID){
				QSet<int> ts=r.internalActivitiesList[ai].iActivityTagsSet;
				ts.intersect(this->internalTagsSet);
				assert(ts.count()<=1);
				int at=-1;
				if(!ts.isEmpty())
					at=*ts.constBegin();

				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetableActivityTag[d2][h2+dur]==-1);
					crtRoomsTimetableActivityTag[d2][h2+dur]=at;
				}
			}
		}
	}
	/////////////

	for(int d=0; d<r.nDaysPerWeek; d++){
		QSet<int> usedTags;
		for(int h=0; h<r.nHoursPerDay; h++)
			if(crtRoomsTimetableActivityTag[d][h]>=0)
				usedTags.insert(crtRoomsTimetableActivityTag[d][h]);

		if(usedTags.count() > this->maxTags)
			nbroken++;
	}

	assert(weightPercentage==100);

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToActivityTag(const QString& s)
{
	return tagsList.contains(s);
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomMaxActivityTagsPerDayFromSet::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::hasWrongDayOrHour(Rules& r)
{
	return this->maxTags > r.nHoursPerDay;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomMaxActivityTagsPerDayFromSet::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(this->maxTags > r.nHoursPerDay)
		this->maxTags=r.nHoursPerDay;

	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomMaxActivityTagsPerDayFromSet::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomMaxActivityTagsPerRealDayFromSet::ConstraintRoomMaxActivityTagsPerRealDayFromSet()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_REAL_DAY_FROM_SET;
}

ConstraintRoomMaxActivityTagsPerRealDayFromSet::ConstraintRoomMaxActivityTagsPerRealDayFromSet(double wp, const QString& rn, int mtg, const QList<QString>& tgl)
	 : SpaceConstraint(wp)
{
	this->room = rn;
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_REAL_DAY_FROM_SET;
	
	this->maxTags=mtg;
	this->tagsList=tgl;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room max activity tags per real day from a set is wrong because it refers to a nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	internalTagsSet.clear();
	for(const QString& at : std::as_const(tagsList)){
		int tgi=r.activityTagsHash.value(at, -1);
		
		if(tgi==-1){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Activity tag %1 is not existing in the following constraint. Please edit or remove the constraint. Constraint is:\n%2").arg(at).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		
		assert(tgi>=0);
		internalTagsSet.insert(tgi);
	}
	
	return true;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomMaxActivityTagsPerRealDayFromSet::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomMaxActivityTagsPerRealDayFromSet>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Number_of_Activity_Tags>"+QString::number(tagsList.count())+"</Number_of_Activity_Tags>\n";
	for(const QString& atn : std::as_const(tagsList))
		s+=IL3+"<Activity_Tag>"+protect(atn)+"</Activity_Tag>\n";
	s+=IL3+"<Maximum_Allowed_Activity_Tags>"+QString::number(maxTags)+"</Maximum_Allowed_Activity_Tags>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomMaxActivityTagsPerRealDayFromSet>\n";
	return s;
}

QString ConstraintRoomMaxActivityTagsPerRealDayFromSet::getDescription(Rules& r){
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Room max activity tags per real day from a set");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();
	s+=tr("SAT:%1", "Set of activity tags").arg(tagsList.join(translatedCommaSpace()));s+=translatedCommaSpace();
	s+=tr("MT:%1", "Max number of tags").arg(maxTags);

	return begin+s+end;
}

QString ConstraintRoomMaxActivityTagsPerRealDayFromSet::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("A room must respect a maximum number of activity tags per real day from a set");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Room=%1").arg(this->room);s+="\n";

	s+=tr("Set of activity tags=%1").arg(tagsList.join(translatedCommaSpace()));s+="\n";
	s+=tr("Maximum number of activity tags=%1").arg(maxTags);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomMaxActivityTagsPerRealDayFromSet::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetableActivityTag;
	crtRoomsTimetableActivityTag.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetableActivityTag[d2][h2]=-1;

	for(int ai=0; ai<r.nInternalActivities; ai++){
		if(c.times[ai]!=UNALLOCATED_TIME){
			//if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
			if(c.rooms[ai]==this->room_ID){
				QSet<int> ts=r.internalActivitiesList[ai].iActivityTagsSet;
				ts.intersect(this->internalTagsSet);
				assert(ts.count()<=1);
				int at=-1;
				if(!ts.isEmpty())
					at=*ts.constBegin();

				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetableActivityTag[d2][h2+dur]==-1);
					crtRoomsTimetableActivityTag[d2][h2+dur]=at;
				}
			}
		}
	}
	/////////////

	for(int d=0; d<r.nDaysPerWeek/2; d++){
		QSet<int> usedTags;
		for(int h=0; h<r.nHoursPerDay; h++){
			if(crtRoomsTimetableActivityTag[2*d][h]>=0)
				usedTags.insert(crtRoomsTimetableActivityTag[2*d][h]);
			if(crtRoomsTimetableActivityTag[2*d+1][h]>=0)
				usedTags.insert(crtRoomsTimetableActivityTag[2*d+1][h]);
		}

		if(usedTags.count() > this->maxTags)
			nbroken++;
	}

	assert(weightPercentage==100);

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToActivityTag(const QString& s)
{
	return tagsList.contains(s);
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomMaxActivityTagsPerRealDayFromSet::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::hasWrongDayOrHour(Rules& r)
{
	return this->maxTags > 2*r.nHoursPerDay;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomMaxActivityTagsPerRealDayFromSet::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(this->maxTags > 2*r.nHoursPerDay)
		this->maxTags = 2*r.nHoursPerDay;

	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomMaxActivityTagsPerRealDayFromSet::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomMaxActivityTagsPerWeekFromSet::ConstraintRoomMaxActivityTagsPerWeekFromSet()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET;
}

ConstraintRoomMaxActivityTagsPerWeekFromSet::ConstraintRoomMaxActivityTagsPerWeekFromSet(double wp, const QString& rn, int mtg, const QList<QString>& tgl)
	 : SpaceConstraint(wp)
{
	this->room = rn;
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET;
	
	this->maxTags=mtg;
	this->tagsList=tgl;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::computeInternalStructure(QWidget* parent, Rules& r)
{
	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room max activity tags per week from a set is wrong because it refers to a nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	
	internalTagsSet.clear();
	for(const QString& at : std::as_const(tagsList)){
		int tgi=r.activityTagsHash.value(at, -1);
		
		if(tgi==-1){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Activity tag %1 is not existing in the following constraint. Please edit or remove the constraint. Constraint is:\n%2").arg(at).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		
		assert(tgi>=0);
		internalTagsSet.insert(tgi);
	}
	
	return true;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomMaxActivityTagsPerWeekFromSet::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomMaxActivityTagsPerWeekFromSet>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Number_of_Activity_Tags>"+QString::number(tagsList.count())+"</Number_of_Activity_Tags>\n";
	for(const QString& atn : std::as_const(tagsList))
		s+=IL3+"<Activity_Tag>"+protect(atn)+"</Activity_Tag>\n";
	s+=IL3+"<Maximum_Allowed_Activity_Tags>"+QString::number(maxTags)+"</Maximum_Allowed_Activity_Tags>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomMaxActivityTagsPerWeekFromSet>\n";
	return s;
}

QString ConstraintRoomMaxActivityTagsPerWeekFromSet::getDescription(Rules& r){
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Room max activity tags per week from a set");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();
	s+=tr("SAT:%1", "Set of activity tags").arg(tagsList.join(translatedCommaSpace()));s+=translatedCommaSpace();
	s+=tr("MT:%1", "Max number of tags").arg(maxTags);

	return begin+s+end;
}

QString ConstraintRoomMaxActivityTagsPerWeekFromSet::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("A room must respect a maximum number of activity tags per week from a set");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Room=%1").arg(this->room);s+="\n";

	s+=tr("Set of activity tags=%1").arg(tagsList.join(translatedCommaSpace()));s+="\n";
	s+=tr("Maximum number of activity tags=%1").arg(maxTags);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomMaxActivityTagsPerWeekFromSet::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix2D<int> crtRoomsTimetableActivityTag;
	crtRoomsTimetableActivityTag.resize(r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int d2=0; d2<r.nDaysPerWeek; d2++)
		for(int h2=0; h2<r.nHoursPerDay; h2++)
			crtRoomsTimetableActivityTag[d2][h2]=-1;

	for(int ai=0; ai<r.nInternalActivities; ai++){
		if(c.times[ai]!=UNALLOCATED_TIME){
			//if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
			if(c.rooms[ai]==this->room_ID){
				QSet<int> ts=r.internalActivitiesList[ai].iActivityTagsSet;
				ts.intersect(this->internalTagsSet);
				assert(ts.count()<=1);
				int at=-1;
				if(!ts.isEmpty())
					at=*ts.constBegin();

				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetableActivityTag[d2][h2+dur]==-1);
					crtRoomsTimetableActivityTag[d2][h2+dur]=at;
				}
			}
		}
	}
	/////////////

	QSet<int> usedTags;
	for(int d=0; d<r.nDaysPerWeek; d++)
		for(int h=0; h<r.nHoursPerDay; h++)
			if(crtRoomsTimetableActivityTag[d][h]>=0)
				usedTags.insert(crtRoomsTimetableActivityTag[d][h]);

	if(usedTags.count() > this->maxTags)
		nbroken++;

	assert(weightPercentage==100);

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToActivityTag(const QString& s)
{
	return tagsList.contains(s);
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomMaxActivityTagsPerWeekFromSet::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::hasWrongDayOrHour(Rules& r)
{
	return this->maxTags > r.nDaysPerWeek*r.nHoursPerDay;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomMaxActivityTagsPerWeekFromSet::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(this->maxTags > r.nDaysPerWeek*r.nHoursPerDay)
		this->maxTags = r.nDaysPerWeek*r.nHoursPerDay;

	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomMaxActivityTagsPerWeekFromSet::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomPairOfMutuallyExclusiveTimeSlots::ConstraintRoomPairOfMutuallyExclusiveTimeSlots()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS;
}

ConstraintRoomPairOfMutuallyExclusiveTimeSlots::ConstraintRoomPairOfMutuallyExclusiveTimeSlots(double wp, const QString& _room, int d1, int h1, int d2, int h2)
 : SpaceConstraint(wp)
 {
	this->room=_room;
	this->day1=d1;
	this->hour1=h1;
	this->day2=d2;
	this->hour2=h2;

	this->type=CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::computeInternalStructure(QWidget* parent, Rules& r)
{
	room_ID=r.roomsHash.value(room, -1);
	assert(this->room_ID>=0);

	if(this->day1 >= r.nDaysPerWeek){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive time slots is wrong because the first time slot's day refers to a removed day. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(this->hour1 >= r.nHoursPerDay){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive time slots is wrong because the first time slot's hour refers to a removed hour. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(this->day2 >= r.nDaysPerWeek){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive time slots is wrong because the second time slot's day refers to a removed day. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(this->hour2 >= r.nHoursPerDay){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive time slots is wrong because the second time slot's hour refers to a removed hour. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	if(this->day1==this->day2 && this->hour1==this->hour2){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive time slots is wrong because the two time slots are the same. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomPairOfMutuallyExclusiveTimeSlots::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomPairOfMutuallyExclusiveTimeSlots>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<First_Time_Slot>\n";
	s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->day1])+"</Day>\n";
	s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->hour1])+"</Hour>\n";
	s+=IL3+"</First_Time_Slot>\n";

	s+=IL3+"<Second_Time_Slot>\n";
	s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->day2])+"</Day>\n";
	s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->hour2])+"</Hour>\n";
	s+=IL3+"</Second_Time_Slot>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomPairOfMutuallyExclusiveTimeSlots>\n";
	return s;
}

QString ConstraintRoomPairOfMutuallyExclusiveTimeSlots::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	s+=tr("Room pair of mutually exclusive time slots");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	s+=tr("FTS:%1", "First time slot").arg(r.daysOfTheWeek[this->day1]+" "+r.hoursOfTheDay[this->hour1]);s+=translatedCommaSpace();
	s+=tr("STS:%1", "Second time slot").arg(r.daysOfTheWeek[this->day2]+" "+r.hoursOfTheDay[this->hour2]);

	return begin+s+end;
}

QString ConstraintRoomPairOfMutuallyExclusiveTimeSlots::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("A room has a pair of mutually exclusive time slots");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Room=%1").arg(this->room);s+="\n";

	s+=tr("First time slot=%1").arg(r.daysOfTheWeek[this->day1]+" "+r.hoursOfTheDay[this->hour1]);s+="\n";
	s+=tr("Second time slot=%1").arg(r.daysOfTheWeek[this->day2]+" "+r.hoursOfTheDay[this->hour2]);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomPairOfMutuallyExclusiveTimeSlots::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int i=this->room_ID;

	if(roomsMatrix[i][this->day1][this->hour1]>0 && roomsMatrix[i][this->day2][this->hour2]>0){
		nbroken++;

		if(conflictsString!=nullptr){
			QString s=(tr(
			 "Space constraint room pair of mutually exclusive time slots broken for room %1, first time slot's day %2, first time slot's hour %3, second time slot's day %4, second time slot's hour %5.")
			 .arg(r.internalRoomsList[i]->name)
			 .arg(r.daysOfTheWeek[day1])
			 .arg(r.hoursOfTheDay[hour1])
			 .arg(r.daysOfTheWeek[day2])
			 .arg(r.hoursOfTheDay[hour2])
			 )
			 +" "
			 +
			 (tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100)));
			
			dl.append(s);
			cl.append(weightPercentage/100);
			
			*conflictsString+= s+"\n";
		}
	}

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t)

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomPairOfMutuallyExclusiveTimeSlots::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::hasWrongDayOrHour(Rules& r)
{
	if(day1>=r.nDaysPerWeek)
		return true;
	if(hour1>=r.nHoursPerDay)
		return true;
	if(day2>=r.nDaysPerWeek)
		return true;
	if(hour2>=r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveTimeSlots::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);
	
	return true;
}

void ConstraintRoomPairOfMutuallyExclusiveTimeSlots::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	day1=newExistingDaysHash.value(day1, r.nDaysPerWeek);
	day2=newExistingDaysHash.value(day2, r.nDaysPerWeek);
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS;
}

ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots(double wp, const QString& _room,
 const QList<int>& sd1, const QList<int>& sh1, const QList<int>& sd2, const QList<int>& sh2)
 : SpaceConstraint(wp)
 {
	this->room=_room;
	this->selectedDays1=sd1;
	this->selectedHours1=sh1;
	this->selectedDays2=sd2;
	this->selectedHours2=sh2;

	this->type=CONSTRAINT_ROOM_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::computeInternalStructure(QWidget* parent, Rules& r)
{
	room_ID=r.roomsHash.value(room, -1);
	assert(this->room_ID>=0);

	assert(selectedDays1.count()==selectedHours1.count());
	assert(selectedDays2.count()==selectedHours2.count());

	if(selectedDays1.count()==0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive sets of time slots is wrong because the first set of selected time slots is empty. Please correct"
		 " and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%1")
		 .arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(selectedDays2.count()==0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive sets of time slots is wrong because the second set of selected time slots is empty. Please correct"
		 " and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%1")
		 .arg(this->getDetailedDescription(r)));
		
		return false;
	}

	set1.clear();
	list1.clear();
	set2.clear();
	list2.clear();
	for(int k=0; k<selectedDays1.count(); k++){
		int d=selectedDays1.at(k);
		int h=selectedHours1.at(k);
		if(d>=0 && d<r.nDaysPerWeek && h>=0 && h<r.nHoursPerDay){
			set1.insert(d+h*r.nDaysPerWeek);
			list1.append(d+h*r.nDaysPerWeek);
		}
	}
	for(int k=0; k<selectedDays2.count(); k++){
		int d=selectedDays2.at(k);
		int h=selectedHours2.at(k);
		if(d>=0 && d<r.nDaysPerWeek && h>=0 && h<r.nHoursPerDay){
			set2.insert(d+h*r.nDaysPerWeek);
			list2.append(d+h*r.nDaysPerWeek);
		}
	}

	if(set1.intersects(set2)){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room pair of mutually exclusive sets of time slots is wrong because the two sets of time slots have at least one common time slot. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Number_of_Selected_Time_Slots_in_First_Set>"+QString::number(this->selectedDays1.count())+"</Number_of_Selected_Time_Slots_in_First_Set>\n";
	for(int i=0; i<this->selectedDays1.count(); i++){
		s+=IL3+"<Selected_Time_Slot_in_First_Set>\n";
		s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->selectedDays1.at(i)])+"</Day>\n";
		s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->selectedHours1.at(i)])+"</Hour>\n";
		s+=IL3+"</Selected_Time_Slot_in_First_Set>\n";
	}

	s+=IL3+"<Number_of_Selected_Time_Slots_in_Second_Set>"+QString::number(this->selectedDays2.count())+"</Number_of_Selected_Time_Slots_in_Second_Set>\n";
	for(int i=0; i<this->selectedDays2.count(); i++){
		s+=IL3+"<Selected_Time_Slot_in_Second_Set>\n";
		s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->selectedDays2.at(i)])+"</Day>\n";
		s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->selectedHours2.at(i)])+"</Hour>\n";
		s+=IL3+"</Selected_Time_Slot_in_Second_Set>\n";
	}

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots>\n";
	return s;
}

QString ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	s+=tr("Room pair of mutually exclusive sets of time slots");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	QString timeslots1=QString("");
	for(int i=0; i<this->selectedDays1.count(); i++)
		timeslots1+=r.daysOfTheWeek[selectedDays1.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours1.at(i)]+translatedCommaSpace();
	timeslots1.chop(translatedCommaSpace().size());

	QString timeslots2=QString("");
	for(int i=0; i<this->selectedDays2.count(); i++)
		timeslots2+=r.daysOfTheWeek[selectedDays2.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours2.at(i)]+translatedCommaSpace();
	timeslots2.chop(translatedCommaSpace().size());

	s+=tr("FSoSTS:%1", "First set of selected time slots").arg(timeslots1);s+=translatedCommaSpace();
	s+=tr("SSoSTS:%1", "Second set of selected time slots").arg(timeslots2);

	return begin+s+end;
}

QString ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(showTeacherDetails);

	if(!richText){
		QString s=tr("Space constraint");s+="\n";
		s+=tr("A room has a pair of mutually exclusive sets of time slots");s+="\n";
		s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
		s+=tr("Room=%1").arg(this->room);s+="\n";

		QString timeslots1=QString("");
		for(int i=0; i<this->selectedDays1.count(); i++)
			timeslots1+=r.daysOfTheWeek[selectedDays1.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours1.at(i)]+translatedCommaSpace();
		timeslots1.chop(translatedCommaSpace().size());

		QString timeslots2=QString("");
		for(int i=0; i<this->selectedDays2.count(); i++)
			timeslots2+=r.daysOfTheWeek[selectedDays2.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours2.at(i)]+translatedCommaSpace();
		timeslots2.chop(translatedCommaSpace().size());

		s+=tr("First set of selected time slots=%1").arg(timeslots1);s+="\n";
		s+=tr("Second set of selected time slots=%1").arg(timeslots2);s+="\n";

		if(!active){
			s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s+="\n";
		}
		if(!comments.isEmpty()){
			s+=tr("Comments=%1").arg(comments);
			s+="\n";
		}

		return s;
	}
	else{
		QString s1=tr("Space constraint");s1+="\n";
		s1+=tr("A room has a pair of mutually exclusive sets of time slots");s1+="\n";
		s1+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s1+="\n";
		s1+=tr("Room=%1").arg(this->room);s1+="\n";

		s1+=tr("First set of selected time slots:");
		s1+="\n";
		//the first Boolean is 'direct', the second Boolean is 'not available/selected', the third Boolean is 'color'.
		QString s2=listsOfDaysAndHoursToTable(r, selectedDays1, selectedHours1, true, false, colors);
		QString s3;
		s3+="\n";
		s3+=tr("Second set of selected time slots:");
		s3+="\n";
		QString s4=listsOfDaysAndHoursToTable(r, selectedDays2, selectedHours2, true, false, colors);
		QString s5;
		s5+="\n";

		if(!active){
			s5+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s5+="\n";
		}
		if(!comments.isEmpty()){
			s5+=tr("Comments=%1").arg(comments);
			s5+="\n";
		}

		return protect4(s1)+s2+protect4(s3)+s4+protect4(s5);
	}
}

double ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int i=this->room_ID;

	for(int k1=0; k1<selectedDays1.count(); k1++){
		int day1=selectedDays1.at(k1);
		int hour1=selectedHours1.at(k1);
		
		if(roomsMatrix[i][day1][hour1]>0){
			for(int k2=0; k2<selectedDays2.count(); k2++){
				int day2=selectedDays2.at(k2);
				int hour2=selectedHours2.at(k2);

				if(roomsMatrix[i][day2][hour2]>0){
					nbroken++;

					if(conflictsString!=nullptr){
						QString s=(tr(
						 "Space constraint room pair of mutually exclusive sets of time slots broken for room %1, first time slot's day %2, first time slot's hour %3, second time slot's day %4, second time slot's hour %5.")
						 .arg(r.internalRoomsList[i]->name)
						 .arg(r.daysOfTheWeek[day1])
						 .arg(r.hoursOfTheDay[hour1])
						 .arg(r.daysOfTheWeek[day2])
						 .arg(r.hoursOfTheDay[hour2])
						 )
						 +" "
						 +
						 (tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100)));
						
						dl.append(s);
						cl.append(weightPercentage/100);
						
						*conflictsString+= s+"\n";
					}
				}
			}
		}
	}

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::hasWrongDayOrHour(Rules& r)
{
	for(int k1=0; k1<selectedDays1.count(); k1++){
		int day1=selectedDays1.at(k1);
		int hour1=selectedHours1.at(k1);
		
		if(day1>=r.nDaysPerWeek)
			return true;
		if(hour1>=r.nHoursPerDay)
			return true;
	}
	
	for(int k2=0; k2<selectedDays2.count(); k2++){
		int day2=selectedDays2.at(k2);
		int hour2=selectedHours2.at(k2);
		
		if(day2>=r.nDaysPerWeek)
			return true;
		if(hour2>=r.nHoursPerDay)
			return true;
	}
	
	return false;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

bool ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(selectedDays1.count()==selectedHours1.count());
	
	QList<int> newDays1;
	QList<int> newHours1;
	
	for(int i=0; i<selectedDays1.count(); i++)
		if(selectedDays1.at(i)<r.nDaysPerWeek && selectedHours1.at(i)<r.nHoursPerDay){
			newDays1.append(selectedDays1.at(i));
			newHours1.append(selectedHours1.at(i));
		}
	
	selectedDays1=newDays1;
	selectedHours1=newHours1;
	///////
	assert(selectedDays2.count()==selectedHours2.count());
	
	QList<int> newDays2;
	QList<int> newHours2;
	
	for(int i=0; i<selectedDays2.count(); i++)
		if(selectedDays2.at(i)<r.nDaysPerWeek && selectedHours2.at(i)<r.nHoursPerDay){
			newDays2.append(selectedDays2.at(i));
			newHours2.append(selectedHours2.at(i));
		}
	
	selectedDays2=newDays2;
	selectedHours2=newHours2;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomPairOfMutuallyExclusiveSetsOfTimeSlots::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	assert(selectedDays1.count()==selectedHours1.count());
	
	QList<int> newDays1;
	QList<int> newHours1;
	
	for(int i=0; i<selectedDays1.count(); i++)
		if(newExistingDaysHash.contains(selectedDays1.at(i))){
			newDays1.append(newExistingDaysHash.value(selectedDays1.at(i)));
			newHours1.append(selectedHours1.at(i));
		}
	
	selectedDays1=newDays1;
	selectedHours1=newHours1;
	
	assert(selectedDays2.count()==selectedHours2.count());
	
	QList<int> newDays2;
	QList<int> newHours2;
	
	for(int i=0; i<selectedDays2.count(); i++)
		if(newExistingDaysHash.contains(selectedDays2.at(i))){
			newDays2.append(newExistingDaysHash.value(selectedDays2.at(i)));
			newHours2.append(selectedHours2.at(i));
		}
	
	selectedDays2=newDays2;
	selectedHours2=newHours2;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_OCCUPIES_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION;
}

ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection(double wp, const QString& _room,
 int mos, const QList<QList<int>>& sd, const QList<QList<int>>& sh)
 : SpaceConstraint(wp)
 {
	this->room=_room;
	this->maxOccupiedSets=mos;
	this->selectedDays=sd;
	this->selectedHours=sh;

	this->type=CONSTRAINT_ROOM_OCCUPIES_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::computeInternalStructure(QWidget* parent, Rules& r)
{
	room_ID=r.roomsHash.value(room, -1);
	assert(this->room_ID>=0);

	assert(selectedDays.count()==selectedHours.count());

	if(selectedDays.count()<2){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room occupies max sets of time slots from selection is wrong because the selection contains less than two sets of time"
		 " slots. Please correct and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%1")
		 .arg(this->getDetailedDescription(r)));
		
		return false;
	}

	listOfSets.clear();
	listOfLists.clear();
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& cdays=selectedDays.at(q);
		const QList<int>& chours=selectedHours.at(q);
		assert(cdays.count()==chours.count());
		QSet<int> ts;
		QList<int> tl;
		for(int k=0; k<cdays.count(); k++){
			int d=cdays.at(k);
			int h=chours.at(k);
			if(d>=0 && d<r.nDaysPerWeek && h>=0 && h<r.nHoursPerDay){
				ts.insert(d+h*r.nDaysPerWeek);
				tl.append(d+h*r.nDaysPerWeek);
			}
		}
		assert(ts.count()==tl.count());
		if(tl.count()==0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Constraint room occupies max sets of time slots from selection is wrong because the set number %1 of selected time slots is empty. Please correct"
			 " and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%2")
			 .arg(q+1).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		listOfSets.append(ts);
		listOfLists.append(tl);
	}

	for(int i=0; i<listOfSets.count()-1; i++){
		const QSet<int>& set1=listOfSets.at(i);
		for(int j=i+1; j<listOfSets.count(); j++){
			const QSet<int>& set2=listOfSets.at(j);
			if(set1.intersects(set2)){
				SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
				 tr("Constraint room occupies max sets of time slots from selection is wrong because the set number %1 of selected time slots and the set number %2 of selected time slots have at least one common time slot. Please correct"
				 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%3")
				 .arg(i+1)
				 .arg(j+1)
				 .arg(this->getDetailedDescription(r)));
				
				return false;
			}
		}
	}

	return true;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Maximum_Number_of_Occupied_Sets>"+CustomFETString::number(this->maxOccupiedSets)+"</Maximum_Number_of_Occupied_Sets>\n";

	s+=IL3+"<Number_of_Selected_Sets_of_Time_Slots>"+QString::number(this->selectedDays.count())+"</Number_of_Selected_Sets_of_Time_Slots>\n";
	for(int i=0; i<this->selectedDays.count(); i++){
		const QList<int>& days=selectedDays.at(i);
		const QList<int>& hours=selectedHours.at(i);
		s+=IL3+"<Selected_Set_of_Time_Slots>\n";
		s+=IL4+"<Number_of_Selected_Time_Slots>"+QString::number(days.count())+"</Number_of_Selected_Time_Slots>\n";
		for(int j=0; j<days.count(); j++){
			s+=IL4+"<Selected_Time_Slot>\n";
			s+=IL5+"<Day>"+protect(r.daysOfTheWeek[days.at(j)])+"</Day>\n";
			s+=IL5+"<Hour>"+protect(r.hoursOfTheDay[hours.at(j)])+"</Hour>\n";
			s+=IL4+"</Selected_Time_Slot>\n";
		}
		s+=IL3+"</Selected_Set_of_Time_Slots>\n";
	}

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection>\n";
	return s;
}

QString ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	s+=tr("Room occupies max sets of time slots from selection");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	s+=tr("MOS:%1", "Max occupied sets").arg(this->maxOccupiedSets);s+=translatedCommaSpace();

	s+=tr("NS:%1", "Number of sets").arg(this->selectedDays.count());s+=translatedCommaSpace();
	
	for(int i=0; i<this->selectedDays.count(); i++){
		const QList<int>& days=selectedDays.at(i);
		const QList<int>& hours=selectedHours.at(i);

		QString timeslots=QString("");
		for(int j=0; j<days.count(); j++)
			timeslots+=r.daysOfTheWeek[days.at(j)]+QString(" ")+r.hoursOfTheDay[hours.at(j)]+translatedCommaSpace();
		timeslots.chop(translatedCommaSpace().size());

		s+=tr("SSTS %1: %2", "The set of selected time slots number %1 is composed of the list of selected time slots %2.").arg(i+1).arg(timeslots)+translatedCommaSpace();
	}
	s.chop(translatedCommaSpace().size());
	
	return begin+s+end;
}

QString ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(showTeacherDetails);

	if(!richText){
		QString s=tr("Space constraint");s+="\n";
		s+=tr("A room occupies a max number of sets of time slots from a selection");s+="\n";
		s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
		s+=tr("Room=%1").arg(this->room);s+="\n";

		s+=tr("Max number of occupied sets=%1").arg(this->maxOccupiedSets);s+="\n";

		s+=tr("Number of sets=%1").arg(this->selectedDays.count());s+="\n";
	
		for(int i=0; i<this->selectedDays.count(); i++){
			const QList<int>& days=selectedDays.at(i);
			const QList<int>& hours=selectedHours.at(i);

			QString timeslots=QString("");
			for(int j=0; j<days.count(); j++)
				timeslots+=r.daysOfTheWeek[days.at(j)]+QString(" ")+r.hoursOfTheDay[hours.at(j)]+translatedCommaSpace();
			timeslots.chop(translatedCommaSpace().size());

			s+=tr("Set of selected time slots number %1=%2", "The set of selected time slots number %1 is composed of the list of selected time slots %2.").arg(i+1).arg(timeslots)+"\n";
		}

		if(!active){
			s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s+="\n";
		}
		if(!comments.isEmpty()){
			s+=tr("Comments=%1").arg(comments);
			s+="\n";
		}

		return s;
	}
	else{
		QString begin=tr("Space constraint");begin+="\n";
		begin+=tr("A room occupies a max number of sets of time slots from a selection");begin+="\n";
		begin+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));begin+="\n";
		begin+=tr("Room=%1").arg(this->room);begin+="\n";

		begin+=tr("Max number of occupied sets=%1").arg(this->maxOccupiedSets);begin+="\n";

		begin+=tr("Number of sets=%1").arg(this->selectedDays.count()); begin+="\n";
		begin+=tr("Sets:", "Sets of time slots"); begin+="\n";
		
		//the Boolean is 'color'.
		QString middle=listsOfListsOfDaysAndHoursToTableOfNumbers(r, selectedDays, selectedHours, colors);

		QString end;
		end+="\n";

		if(!active){
			end+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			end+="\n";
		}
		if(!comments.isEmpty()){
			end+=tr("Comments=%1").arg(comments);
			end+="\n";
		}

		return protect4(begin)+middle+protect4(end);
	}
}

double ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	int i=this->room_ID;
	
	QSet<int> occupiedSets;

	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		for(int j=0; j<days.count(); j++){
			int day=days.at(j);
			int hour=hours.at(j);
			
			if(roomsMatrix[i][day][hour]>0){
				assert(!occupiedSets.contains(q));
				occupiedSets.insert(q);
				break;
			}
		}
	}

	if(occupiedSets.count()>this->maxOccupiedSets){
		nbroken++;

		if(conflictsString!=nullptr){
			QString s=(tr(
			 "Space constraint room occupies max sets of time slots from selection broken for room %1, the room occupies %2 sets of selected time slots,"
			 " but the maximum allowed is %3.")
			 .arg(r.internalRoomsList[i]->name)
			 .arg(occupiedSets.count())
			 .arg(this->maxOccupiedSets)
			 )
			 +" "
			 +
			 (tr("This increases the conflicts total by %1.").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100)));
			
			dl.append(s);
			cl.append(weightPercentage/100);
			
			*conflictsString+= s+"\n";
		}
	}

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::hasWrongDayOrHour(Rules& r)
{
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		for(int j=0; j<days.count(); j++){
			int day=days.at(j);
			int hour=hours.at(j);
			
			if(day>=r.nDaysPerWeek)
				return true;
			if(hour>=r.nHoursPerDay)
				return true;
		}
	}
	
	if(this->maxOccupiedSets > r.nDaysPerWeek*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

bool ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(selectedDays.count()==selectedHours.count());
	
	QList<QList<int>> newSelectedDays;
	QList<QList<int>> newSelectedHours;
	
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		QList<int> newDays;
		QList<int> newHours;
		
		for(int i=0; i<days.count(); i++){
			int day=days.at(i);
			int hour=hours.at(i);
			
			if(day<r.nDaysPerWeek && hour<r.nHoursPerDay){
				newDays.append(day);
				newHours.append(hour);
			}
		}
		
		newSelectedDays.append(newDays);
		newSelectedHours.append(newHours);
	}
	
	selectedDays=newSelectedDays;
	selectedHours=newSelectedHours;

	if(this->maxOccupiedSets > r.nDaysPerWeek*r.nHoursPerDay)
		this->maxOccupiedSets = r.nDaysPerWeek*r.nHoursPerDay;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomOccupiesMaxSetsOfTimeSlotsFromSelection::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	assert(selectedDays.count()==selectedHours.count());
	
	QList<QList<int>> newSelectedDays;
	QList<QList<int>> newSelectedHours;
	
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		QList<int> newDays;
		QList<int> newHours;
		
		for(int i=0; i<days.count(); i++){
			if(newExistingDaysHash.contains(days.at(i))){
				newDays.append(newExistingDaysHash.value(days.at(i)));
				newHours.append(hours.at(i));
			}
		}
		
		newSelectedDays.append(newDays);
		newSelectedHours.append(newHours);
	}
	
	selectedDays=newSelectedDays;
	selectedHours=newSelectedHours;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsMaxActivityTagsPerDayFromSet::ConstraintRoomsMaxActivityTagsPerDayFromSet()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET;
}

ConstraintRoomsMaxActivityTagsPerDayFromSet::ConstraintRoomsMaxActivityTagsPerDayFromSet(double wp, int mtg, const QList<QString>& tgl)
	 : SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_DAY_FROM_SET;
	
	this->maxTags=mtg;
	this->tagsList=tgl;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::computeInternalStructure(QWidget* parent, Rules& r)
{
	internalTagsSet.clear();
	for(const QString& at : std::as_const(tagsList)){
		int tgi=r.activityTagsHash.value(at, -1);
		
		if(tgi==-1){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Activity tag %1 is not existing in the following constraint. Please edit or remove the constraint. Constraint is:\n%2").arg(at).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		
		assert(tgi>=0);
		internalTagsSet.insert(tgi);
	}
	
	return true;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomsMaxActivityTagsPerDayFromSet::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsMaxActivityTagsPerDayFromSet>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<Number_of_Activity_Tags>"+QString::number(tagsList.count())+"</Number_of_Activity_Tags>\n";
	for(const QString& atn : std::as_const(tagsList))
		s+=IL3+"<Activity_Tag>"+protect(atn)+"</Activity_Tag>\n";
	s+=IL3+"<Maximum_Allowed_Activity_Tags>"+QString::number(maxTags)+"</Maximum_Allowed_Activity_Tags>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsMaxActivityTagsPerDayFromSet>\n";
	return s;
}

QString ConstraintRoomsMaxActivityTagsPerDayFromSet::getDescription(Rules& r){
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Rooms max activity tags per day from a set");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("SAT:%1", "Set of activity tags").arg(tagsList.join(translatedCommaSpace()));s+=translatedCommaSpace();
	s+=tr("MT:%1", "Max number of tags").arg(maxTags);

	return begin+s+end;
}

QString ConstraintRoomsMaxActivityTagsPerDayFromSet::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("All rooms must respect a maximum number of activity tags per day from a set");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Set of activity tags=%1").arg(tagsList.join(translatedCommaSpace()));s+="\n";
	s+=tr("Maximum number of activity tags=%1").arg(maxTags);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomsMaxActivityTagsPerDayFromSet::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix3D<int> crtRoomsTimetableActivityTag;
	crtRoomsTimetableActivityTag.resize(r.nInternalRooms, r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int rm=0; rm<r.nInternalRooms; rm++)
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetableActivityTag[rm][d2][h2]=-1;

	for(int ai=0; ai<r.nInternalActivities; ai++){
		if(c.times[ai]!=UNALLOCATED_TIME){
			if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
			//if(c.rooms[ai]==this->room_ID){
				int rm=c.rooms[ai];
				
				QSet<int> ts=r.internalActivitiesList[ai].iActivityTagsSet;
				ts.intersect(this->internalTagsSet);
				assert(ts.count()<=1);
				int at=-1;
				if(!ts.isEmpty())
					at=*ts.constBegin();

				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetableActivityTag[rm][d2][h2+dur]==-1);
					crtRoomsTimetableActivityTag[rm][d2][h2+dur]=at;
				}
			}
		}
	}
	/////////////

	for(int rm=0; rm<r.nInternalRooms; rm++){
		for(int d=0; d<r.nDaysPerWeek; d++){
			QSet<int> usedTags;
			for(int h=0; h<r.nHoursPerDay; h++)
				if(crtRoomsTimetableActivityTag[rm][d][h]>=0)
					usedTags.insert(crtRoomsTimetableActivityTag[rm][d][h]);

			if(usedTags.count() > this->maxTags)
				nbroken++;
		}
	}

	assert(weightPercentage==100);

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToActivityTag(const QString& s)
{
	return tagsList.contains(s);
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsMaxActivityTagsPerDayFromSet::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::hasWrongDayOrHour(Rules& r)
{
	return this->maxTags > r.nHoursPerDay;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomsMaxActivityTagsPerDayFromSet::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(this->maxTags > r.nHoursPerDay)
		this->maxTags=r.nHoursPerDay;

	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomsMaxActivityTagsPerDayFromSet::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsMaxActivityTagsPerRealDayFromSet::ConstraintRoomsMaxActivityTagsPerRealDayFromSet()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_REAL_DAY_FROM_SET;
}

ConstraintRoomsMaxActivityTagsPerRealDayFromSet::ConstraintRoomsMaxActivityTagsPerRealDayFromSet(double wp, int mtg, const QList<QString>& tgl)
	 : SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_REAL_DAY_FROM_SET;
	
	this->maxTags=mtg;
	this->tagsList=tgl;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::computeInternalStructure(QWidget* parent, Rules& r)
{
	internalTagsSet.clear();
	for(const QString& at : std::as_const(tagsList)){
		int tgi=r.activityTagsHash.value(at, -1);
		
		if(tgi==-1){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Activity tag %1 is not existing in the following constraint. Please edit or remove the constraint. Constraint is:\n%2").arg(at).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		
		assert(tgi>=0);
		internalTagsSet.insert(tgi);
	}
	
	return true;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomsMaxActivityTagsPerRealDayFromSet::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsMaxActivityTagsPerRealDayFromSet>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<Number_of_Activity_Tags>"+QString::number(tagsList.count())+"</Number_of_Activity_Tags>\n";
	for(const QString& atn : std::as_const(tagsList))
		s+=IL3+"<Activity_Tag>"+protect(atn)+"</Activity_Tag>\n";
	s+=IL3+"<Maximum_Allowed_Activity_Tags>"+QString::number(maxTags)+"</Maximum_Allowed_Activity_Tags>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsMaxActivityTagsPerRealDayFromSet>\n";
	return s;
}

QString ConstraintRoomsMaxActivityTagsPerRealDayFromSet::getDescription(Rules& r){
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Rooms max activity tags per real day from a set");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("SAT:%1", "Set of activity tags").arg(tagsList.join(translatedCommaSpace()));s+=translatedCommaSpace();
	s+=tr("MT:%1", "Max number of tags").arg(maxTags);

	return begin+s+end;
}

QString ConstraintRoomsMaxActivityTagsPerRealDayFromSet::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("All rooms must respect a maximum number of activity tags per real day from a set");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Set of activity tags=%1").arg(tagsList.join(translatedCommaSpace()));s+="\n";
	s+=tr("Maximum number of activity tags=%1").arg(maxTags);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomsMaxActivityTagsPerRealDayFromSet::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix3D<int> crtRoomsTimetableActivityTag;
	crtRoomsTimetableActivityTag.resize(r.nInternalRooms, r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int rm=0; rm<r.nInternalRooms; rm++)
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetableActivityTag[rm][d2][h2]=-1;

	for(int ai=0; ai<r.nInternalActivities; ai++){
		if(c.times[ai]!=UNALLOCATED_TIME){
			if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
			//if(c.rooms[ai]==this->room_ID){
				int rm=c.rooms[ai];
				
				QSet<int> ts=r.internalActivitiesList[ai].iActivityTagsSet;
				ts.intersect(this->internalTagsSet);
				assert(ts.count()<=1);
				int at=-1;
				if(!ts.isEmpty())
					at=*ts.constBegin();

				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetableActivityTag[rm][d2][h2+dur]==-1);
					crtRoomsTimetableActivityTag[rm][d2][h2+dur]=at;
				}
			}
		}
	}
	/////////////

	for(int rm=0; rm<r.nInternalRooms; rm++){
		for(int d=0; d<r.nDaysPerWeek/2; d++){
			QSet<int> usedTags;
			for(int h=0; h<r.nHoursPerDay; h++){
				if(crtRoomsTimetableActivityTag[rm][2*d][h]>=0)
					usedTags.insert(crtRoomsTimetableActivityTag[rm][2*d][h]);
				if(crtRoomsTimetableActivityTag[rm][2*d+1][h]>=0)
					usedTags.insert(crtRoomsTimetableActivityTag[rm][2*d+1][h]);
			}

			if(usedTags.count() > this->maxTags)
				nbroken++;
		}
	}

	assert(weightPercentage==100);

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToActivityTag(const QString& s)
{
	return tagsList.contains(s);
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsMaxActivityTagsPerRealDayFromSet::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::hasWrongDayOrHour(Rules& r)
{
	return this->maxTags > 2*r.nHoursPerDay;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomsMaxActivityTagsPerRealDayFromSet::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(this->maxTags > 2*r.nHoursPerDay)
		this->maxTags = 2*r.nHoursPerDay;

	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomsMaxActivityTagsPerRealDayFromSet::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsMaxActivityTagsPerWeekFromSet::ConstraintRoomsMaxActivityTagsPerWeekFromSet()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET;
}

ConstraintRoomsMaxActivityTagsPerWeekFromSet::ConstraintRoomsMaxActivityTagsPerWeekFromSet(double wp, int mtg, const QList<QString>& tgl)
	 : SpaceConstraint(wp)
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITY_TAGS_PER_WEEK_FROM_SET;
	
	this->maxTags=mtg;
	this->tagsList=tgl;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::computeInternalStructure(QWidget* parent, Rules& r)
{
	internalTagsSet.clear();
	for(const QString& at : std::as_const(tagsList)){
		int tgi=r.activityTagsHash.value(at, -1);
		
		if(tgi==-1){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Activity tag %1 is not existing in the following constraint. Please edit or remove the constraint. Constraint is:\n%2").arg(at).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		
		assert(tgi>=0);
		internalTagsSet.insert(tgi);
	}
	
	return true;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomsMaxActivityTagsPerWeekFromSet::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsMaxActivityTagsPerWeekFromSet>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<Number_of_Activity_Tags>"+QString::number(tagsList.count())+"</Number_of_Activity_Tags>\n";
	for(const QString& atn : std::as_const(tagsList))
		s+=IL3+"<Activity_Tag>"+protect(atn)+"</Activity_Tag>\n";
	s+=IL3+"<Maximum_Allowed_Activity_Tags>"+QString::number(maxTags)+"</Maximum_Allowed_Activity_Tags>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsMaxActivityTagsPerWeekFromSet>\n";
	return s;
}

QString ConstraintRoomsMaxActivityTagsPerWeekFromSet::getDescription(Rules& r){
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=tr("Rooms max activity tags per week from a set");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("SAT:%1", "Set of activity tags").arg(tagsList.join(translatedCommaSpace()));s+=translatedCommaSpace();
	s+=tr("MT:%1", "Max number of tags").arg(maxTags);

	return begin+s+end;
}

QString ConstraintRoomsMaxActivityTagsPerWeekFromSet::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails){
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("All rooms must respect a maximum number of activity tags per week from a set");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Set of activity tags=%1").arg(tagsList.join(translatedCommaSpace()));s+="\n";
	s+=tr("Maximum number of activity tags=%1").arg(maxTags);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomsMaxActivityTagsPerWeekFromSet::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	Matrix3D<int> crtRoomsTimetableActivityTag;
	crtRoomsTimetableActivityTag.resize(r.nInternalRooms, r.nDaysPerWeek, r.nHoursPerDay);
	
	for(int rm=0; rm<r.nInternalRooms; rm++)
		for(int d2=0; d2<r.nDaysPerWeek; d2++)
			for(int h2=0; h2<r.nHoursPerDay; h2++)
				crtRoomsTimetableActivityTag[rm][d2][h2]=-1;

	for(int ai=0; ai<r.nInternalActivities; ai++){
		if(c.times[ai]!=UNALLOCATED_TIME){
			if(c.rooms[ai]!=UNSPECIFIED_ROOM && c.rooms[ai]!=UNALLOCATED_SPACE){
			//if(c.rooms[ai]==this->room_ID){
				int rm=c.rooms[ai];
				
				QSet<int> ts=r.internalActivitiesList[ai].iActivityTagsSet;
				ts.intersect(this->internalTagsSet);
				assert(ts.count()<=1);
				int at=-1;
				if(!ts.isEmpty())
					at=*ts.constBegin();

				int d2=c.times[ai]%r.nDaysPerWeek;
				int h2=c.times[ai]/r.nDaysPerWeek;
				
				for(int dur=0; dur<r.internalActivitiesList[ai].duration; dur++){
					assert(h2+dur<r.nHoursPerDay);
					assert(crtRoomsTimetableActivityTag[rm][d2][h2+dur]==-1);
					crtRoomsTimetableActivityTag[rm][d2][h2+dur]=at;
				}
			}
		}
	}
	/////////////

	for(int rm=0; rm<r.nInternalRooms; rm++){
		QSet<int> usedTags;
		for(int d=0; d<r.nDaysPerWeek; d++)
			for(int h=0; h<r.nHoursPerDay; h++)
				if(crtRoomsTimetableActivityTag[rm][d][h]>=0)
					usedTags.insert(crtRoomsTimetableActivityTag[rm][d][h]);

		if(usedTags.count() > this->maxTags)
			nbroken++;
	}

	assert(weightPercentage==100);

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToActivityTag(const QString& s)
{
	return tagsList.contains(s);
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsMaxActivityTagsPerWeekFromSet::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::hasWrongDayOrHour(Rules& r)
{
	return this->maxTags > r.nDaysPerWeek*r.nHoursPerDay;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomsMaxActivityTagsPerWeekFromSet::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	if(this->maxTags > r.nDaysPerWeek*r.nHoursPerDay)
		this->maxTags = r.nDaysPerWeek*r.nHoursPerDay;

	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomsMaxActivityTagsPerWeekFromSet::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::ConstraintRoomsPairOfMutuallyExclusiveTimeSlots()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS;
}

ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::ConstraintRoomsPairOfMutuallyExclusiveTimeSlots(double wp, int d1, int h1, int d2, int h2)
 : SpaceConstraint(wp)
 {
	this->day1=d1;
	this->hour1=h1;
	this->day2=d2;
	this->hour2=h2;

	this->type=CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_TIME_SLOTS;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::computeInternalStructure(QWidget* parent, Rules& r)
{
	if(this->day1 >= r.nDaysPerWeek){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive time slots is wrong because the first time slot's day refers to a removed day. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(this->hour1 >= r.nHoursPerDay){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive time slots is wrong because the first time slot's hour refers to a removed hour. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(this->day2 >= r.nDaysPerWeek){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive time slots is wrong because the second time slot's day refers to a removed day. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(this->hour2 >= r.nHoursPerDay){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive time slots is wrong because the second time slot's hour refers to a removed hour. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	if(this->day1==this->day2 && this->hour1==this->hour2){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive time slots is wrong because the two time slots are the same. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsPairOfMutuallyExclusiveTimeSlots>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<First_Time_Slot>\n";
	s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->day1])+"</Day>\n";
	s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->hour1])+"</Hour>\n";
	s+=IL3+"</First_Time_Slot>\n";

	s+=IL3+"<Second_Time_Slot>\n";
	s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->day2])+"</Day>\n";
	s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->hour2])+"</Hour>\n";
	s+=IL3+"</Second_Time_Slot>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsPairOfMutuallyExclusiveTimeSlots>\n";
	return s;
}

QString ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	s+=tr("Rooms pair of mutually exclusive time slots");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("FTS:%1", "First time slot").arg(r.daysOfTheWeek[this->day1]+" "+r.hoursOfTheDay[this->hour1]);s+=translatedCommaSpace();
	s+=tr("STS:%1", "Second time slot").arg(r.daysOfTheWeek[this->day2]+" "+r.hoursOfTheDay[this->hour2]);

	return begin+s+end;
}

QString ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	QString s=tr("Space constraint");s+="\n";
	s+=tr("All rooms have a pair of mutually exclusive time slots");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("First time slot=%1").arg(r.daysOfTheWeek[this->day1]+" "+r.hoursOfTheDay[this->hour1]);s+="\n";
	s+=tr("Second time slot=%1").arg(r.daysOfTheWeek[this->day2]+" "+r.hoursOfTheDay[this->hour2]);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	for(int i=0; i<r.nInternalRooms; i++){
		if(roomsMatrix[i][this->day1][this->hour1]>0 && roomsMatrix[i][this->day2][this->hour2]>0){
			nbroken++;

			if(conflictsString!=nullptr){
				QString s=(tr(
				 "Space constraint rooms pair of mutually exclusive time slots broken for room %1, first time slot's day %2, first time slot's hour %3, second time slot's day %4, second time slot's hour %5.")
				 .arg(r.internalRoomsList[i]->name)
				 .arg(r.daysOfTheWeek[day1])
				 .arg(r.hoursOfTheDay[hour1])
				 .arg(r.daysOfTheWeek[day2])
				 .arg(r.hoursOfTheDay[hour2])
				 )
				 +" "
				 +
				 (tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100)));
				
				dl.append(s);
				cl.append(weightPercentage/100);
				
				*conflictsString+= s+"\n";
			}
		}
	}

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t)

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::hasWrongDayOrHour(Rules& r)
{
	if(day1>=r.nDaysPerWeek)
		return true;
	if(hour1>=r.nHoursPerDay)
		return true;
	if(day2>=r.nDaysPerWeek)
		return true;
	if(hour2>=r.nHoursPerDay)
		return true;
	
	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);
	
	return true;
}

void ConstraintRoomsPairOfMutuallyExclusiveTimeSlots::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	day1=newExistingDaysHash.value(day1, r.nDaysPerWeek);
	day2=newExistingDaysHash.value(day2, r.nDaysPerWeek);
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS;
}

ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots(double wp,
 const QList<int>& sd1, const QList<int>& sh1, const QList<int>& sd2, const QList<int>& sh2)
 : SpaceConstraint(wp)
 {
	this->selectedDays1=sd1;
	this->selectedHours1=sh1;
	this->selectedDays2=sd2;
	this->selectedHours2=sh2;

	this->type=CONSTRAINT_ROOMS_PAIR_OF_MUTUALLY_EXCLUSIVE_SETS_OF_TIME_SLOTS;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::computeInternalStructure(QWidget* parent, Rules& r)
{
	assert(selectedDays1.count()==selectedHours1.count());
	assert(selectedDays2.count()==selectedHours2.count());

	if(selectedDays1.count()==0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive sets of time slots is wrong because the first set of selected time slots is empty. Please correct"
		 " and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%1")
		 .arg(this->getDetailedDescription(r)));
		
		return false;
	}
	if(selectedDays2.count()==0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive sets of time slots is wrong because the second set of selected time slots is empty. Please correct"
		 " and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%1")
		 .arg(this->getDetailedDescription(r)));
		
		return false;
	}

	set1.clear();
	list1.clear();
	set2.clear();
	list2.clear();
	for(int k=0; k<selectedDays1.count(); k++){
		int d=selectedDays1.at(k);
		int h=selectedHours1.at(k);
		if(d>=0 && d<r.nDaysPerWeek && h>=0 && h<r.nHoursPerDay){
			set1.insert(d+h*r.nDaysPerWeek);
			list1.append(d+h*r.nDaysPerWeek);
		}
	}
	for(int k=0; k<selectedDays2.count(); k++){
		int d=selectedDays2.at(k);
		int h=selectedHours2.at(k);
		if(d>=0 && d<r.nDaysPerWeek && h>=0 && h<r.nHoursPerDay){
			set2.insert(d+h*r.nDaysPerWeek);
			list2.append(d+h*r.nDaysPerWeek);
		}
	}

	if(set1.intersects(set2)){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms pair of mutually exclusive sets of time slots is wrong because the two sets of time slots have at least one common time slot. Please correct"
		 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	return true;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<Number_of_Selected_Time_Slots_in_First_Set>"+QString::number(this->selectedDays1.count())+"</Number_of_Selected_Time_Slots_in_First_Set>\n";
	for(int i=0; i<this->selectedDays1.count(); i++){
		s+=IL3+"<Selected_Time_Slot_in_First_Set>\n";
		s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->selectedDays1.at(i)])+"</Day>\n";
		s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->selectedHours1.at(i)])+"</Hour>\n";
		s+=IL3+"</Selected_Time_Slot_in_First_Set>\n";
	}

	s+=IL3+"<Number_of_Selected_Time_Slots_in_Second_Set>"+QString::number(this->selectedDays2.count())+"</Number_of_Selected_Time_Slots_in_Second_Set>\n";
	for(int i=0; i<this->selectedDays2.count(); i++){
		s+=IL3+"<Selected_Time_Slot_in_Second_Set>\n";
		s+=IL4+"<Day>"+protect(r.daysOfTheWeek[this->selectedDays2.at(i)])+"</Day>\n";
		s+=IL4+"<Hour>"+protect(r.hoursOfTheDay[this->selectedHours2.at(i)])+"</Hour>\n";
		s+=IL3+"</Selected_Time_Slot_in_Second_Set>\n";
	}

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots>\n";
	return s;
}

QString ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	s+=tr("Rooms pair of mutually exclusive sets of time slots");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	QString timeslots1=QString("");
	for(int i=0; i<this->selectedDays1.count(); i++)
		timeslots1+=r.daysOfTheWeek[selectedDays1.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours1.at(i)]+translatedCommaSpace();
	timeslots1.chop(translatedCommaSpace().size());

	QString timeslots2=QString("");
	for(int i=0; i<this->selectedDays2.count(); i++)
		timeslots2+=r.daysOfTheWeek[selectedDays2.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours2.at(i)]+translatedCommaSpace();
	timeslots2.chop(translatedCommaSpace().size());

	s+=tr("FSoSTS:%1", "First set of selected time slots").arg(timeslots1);s+=translatedCommaSpace();
	s+=tr("SSoSTS:%1", "Second set of selected time slots").arg(timeslots2);

	return begin+s+end;
}

QString ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(showTeacherDetails);

	if(!richText){
		QString s=tr("Space constraint");s+="\n";
		s+=tr("All rooms have a pair of mutually exclusive sets of time slots");s+="\n";
		s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

		QString timeslots1=QString("");
		for(int i=0; i<this->selectedDays1.count(); i++)
			timeslots1+=r.daysOfTheWeek[selectedDays1.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours1.at(i)]+translatedCommaSpace();
		timeslots1.chop(translatedCommaSpace().size());

		QString timeslots2=QString("");
		for(int i=0; i<this->selectedDays2.count(); i++)
			timeslots2+=r.daysOfTheWeek[selectedDays2.at(i)]+QString(" ")+r.hoursOfTheDay[selectedHours2.at(i)]+translatedCommaSpace();
		timeslots2.chop(translatedCommaSpace().size());

		s+=tr("First set of selected time slots=%1").arg(timeslots1);s+="\n";
		s+=tr("Second set of selected time slots=%1").arg(timeslots2);s+="\n";

		if(!active){
			s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s+="\n";
		}
		if(!comments.isEmpty()){
			s+=tr("Comments=%1").arg(comments);
			s+="\n";
		}

		return s;
	}
	else{
		QString s1=tr("Space constraint");s1+="\n";
		s1+=tr("All rooms have a pair of mutually exclusive sets of time slots");s1+="\n";
		s1+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s1+="\n";

		s1+=tr("First set of selected time slots:");
		s1+="\n";
		//the first Boolean is 'direct', the second Boolean is 'not available/selected', the third Boolean is 'color'.
		QString s2=listsOfDaysAndHoursToTable(r, selectedDays1, selectedHours1, true, false, colors);
		QString s3;
		s3+="\n";
		s3+=tr("Second set of selected time slots:");
		s3+="\n";
		QString s4=listsOfDaysAndHoursToTable(r, selectedDays2, selectedHours2, true, false, colors);
		QString s5;
		s5+="\n";

		if(!active){
			s5+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s5+="\n";
		}
		if(!comments.isEmpty()){
			s5+=tr("Comments=%1").arg(comments);
			s5+="\n";
		}

		return protect4(s1)+s2+protect4(s3)+s4+protect4(s5);
	}
}

double ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	for(int i=0; i<r.nInternalRooms; i++){
		for(int k1=0; k1<selectedDays1.count(); k1++){
			int day1=selectedDays1.at(k1);
			int hour1=selectedHours1.at(k1);
			
			if(roomsMatrix[i][day1][hour1]>0){
				for(int k2=0; k2<selectedDays2.count(); k2++){
					int day2=selectedDays2.at(k2);
					int hour2=selectedHours2.at(k2);

					if(roomsMatrix[i][day2][hour2]>0){
						nbroken++;

						if(conflictsString!=nullptr){
							QString s=(tr(
							 "Space constraint rooms pair of mutually exclusive sets of time slots broken for room %1, first time slot's day %2, first time slot's hour %3, second time slot's day %4, second time slot's hour %5.")
							 .arg(r.internalRoomsList[i]->name)
							 .arg(r.daysOfTheWeek[day1])
							 .arg(r.hoursOfTheDay[hour1])
							 .arg(r.daysOfTheWeek[day2])
							 .arg(r.hoursOfTheDay[hour2])
							 )
							 +" "
							 +
							 (tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100)));
							
							dl.append(s);
							cl.append(weightPercentage/100);
							
							*conflictsString+= s+"\n";
						}
					}
				}
			}
		}
	}

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::hasWrongDayOrHour(Rules& r)
{
	for(int k1=0; k1<selectedDays1.count(); k1++){
		int day1=selectedDays1.at(k1);
		int hour1=selectedHours1.at(k1);
		
		if(day1>=r.nDaysPerWeek)
			return true;
		if(hour1>=r.nHoursPerDay)
			return true;
	}
	
	for(int k2=0; k2<selectedDays2.count(); k2++){
		int day2=selectedDays2.at(k2);
		int hour2=selectedHours2.at(k2);
		
		if(day2>=r.nDaysPerWeek)
			return true;
		if(hour2>=r.nHoursPerDay)
			return true;
	}
	
	return false;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

bool ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(selectedDays1.count()==selectedHours1.count());
	
	QList<int> newDays1;
	QList<int> newHours1;
	
	for(int i=0; i<selectedDays1.count(); i++)
		if(selectedDays1.at(i)<r.nDaysPerWeek && selectedHours1.at(i)<r.nHoursPerDay){
			newDays1.append(selectedDays1.at(i));
			newHours1.append(selectedHours1.at(i));
		}
	
	selectedDays1=newDays1;
	selectedHours1=newHours1;
	///////
	assert(selectedDays2.count()==selectedHours2.count());
	
	QList<int> newDays2;
	QList<int> newHours2;
	
	for(int i=0; i<selectedDays2.count(); i++)
		if(selectedDays2.at(i)<r.nDaysPerWeek && selectedHours2.at(i)<r.nHoursPerDay){
			newDays2.append(selectedDays2.at(i));
			newHours2.append(selectedHours2.at(i));
		}
	
	selectedDays2=newDays2;
	selectedHours2=newHours2;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomsPairOfMutuallyExclusiveSetsOfTimeSlots::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	assert(selectedDays1.count()==selectedHours1.count());
	
	QList<int> newDays1;
	QList<int> newHours1;
	
	for(int i=0; i<selectedDays1.count(); i++)
		if(newExistingDaysHash.contains(selectedDays1.at(i))){
			newDays1.append(newExistingDaysHash.value(selectedDays1.at(i)));
			newHours1.append(selectedHours1.at(i));
		}
	
	selectedDays1=newDays1;
	selectedHours1=newHours1;
	
	assert(selectedDays2.count()==selectedHours2.count());
	
	QList<int> newDays2;
	QList<int> newHours2;
	
	for(int i=0; i<selectedDays2.count(); i++)
		if(newExistingDaysHash.contains(selectedDays2.at(i))){
			newDays2.append(newExistingDaysHash.value(selectedDays2.at(i)));
			newHours2.append(selectedHours2.at(i));
		}
	
	selectedDays2=newDays2;
	selectedHours2=newHours2;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_OCCUPY_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION;
}

ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection(double wp,
 int mos, const QList<QList<int>>& sd, const QList<QList<int>>& sh)
 : SpaceConstraint(wp)
 {
	this->maxOccupiedSets=mos;
	this->selectedDays=sd;
	this->selectedHours=sh;

	this->type=CONSTRAINT_ROOMS_OCCUPY_MAX_SETS_OF_TIME_SLOTS_FROM_SELECTION;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::computeInternalStructure(QWidget* parent, Rules& r)
{
	assert(selectedDays.count()==selectedHours.count());

	if(selectedDays.count()<2){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint rooms occupy max sets of time slots from selection is wrong because the selection contains less than two sets of time"
		 " slots. Please correct and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%1")
		 .arg(this->getDetailedDescription(r)));
		
		return false;
	}

	listOfSets.clear();
	listOfLists.clear();
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& cdays=selectedDays.at(q);
		const QList<int>& chours=selectedHours.at(q);
		assert(cdays.count()==chours.count());
		QSet<int> ts;
		QList<int> tl;
		for(int k=0; k<cdays.count(); k++){
			int d=cdays.at(k);
			int h=chours.at(k);
			if(d>=0 && d<r.nDaysPerWeek && h>=0 && h<r.nHoursPerDay){
				ts.insert(d+h*r.nDaysPerWeek);
				tl.append(d+h*r.nDaysPerWeek);
			}
		}
		assert(ts.count()==tl.count());
		if(tl.count()==0){
			SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
			 tr("Constraint rooms occupy max sets of time slots from selection is wrong because the set number %1 of selected time slots is empty. Please correct"
			 " and try again. Correcting means editing the constraint and updating information, or removing the constraint. Constraint is:\n%2")
			 .arg(q+1).arg(this->getDetailedDescription(r)));
			
			return false;
		}
		listOfSets.append(ts);
		listOfLists.append(tl);
	}

	for(int i=0; i<listOfSets.count()-1; i++){
		const QSet<int>& set1=listOfSets.at(i);
		for(int j=i+1; j<listOfSets.count(); j++){
			const QSet<int>& set2=listOfSets.at(j);
			if(set1.intersects(set2)){
				SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
				 tr("Constraint rooms occupy max sets of time slots from selection is wrong because the set number %1 of selected time slots and the set number %2 of selected time slots have at least one common time slot. Please correct"
				 " and try again. Correcting means editing the constraint and updating information. Constraint is:\n%3")
				 .arg(i+1)
				 .arg(j+1)
				 .arg(this->getDetailedDescription(r)));
				
				return false;
			}
		}
	}

	return true;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<Maximum_Number_of_Occupied_Sets>"+CustomFETString::number(this->maxOccupiedSets)+"</Maximum_Number_of_Occupied_Sets>\n";

	s+=IL3+"<Number_of_Selected_Sets_of_Time_Slots>"+QString::number(this->selectedDays.count())+"</Number_of_Selected_Sets_of_Time_Slots>\n";
	for(int i=0; i<this->selectedDays.count(); i++){
		const QList<int>& days=selectedDays.at(i);
		const QList<int>& hours=selectedHours.at(i);
		s+=IL3+"<Selected_Set_of_Time_Slots>\n";
		s+=IL4+"<Number_of_Selected_Time_Slots>"+QString::number(days.count())+"</Number_of_Selected_Time_Slots>\n";
		for(int j=0; j<days.count(); j++){
			s+=IL4+"<Selected_Time_Slot>\n";
			s+=IL5+"<Day>"+protect(r.daysOfTheWeek[days.at(j)])+"</Day>\n";
			s+=IL5+"<Hour>"+protect(r.hoursOfTheDay[hours.at(j)])+"</Hour>\n";
			s+=IL4+"</Selected_Time_Slot>\n";
		}
		s+=IL3+"</Selected_Set_of_Time_Slots>\n";
	}

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection>\n";
	return s;
}

QString ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	s+=tr("Rooms occupy max sets of time slots from selection");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("MOS:%1", "Max occupied sets").arg(this->maxOccupiedSets);s+=translatedCommaSpace();

	s+=tr("NS:%1", "Number of sets").arg(this->selectedDays.count());s+=translatedCommaSpace();
	
	for(int i=0; i<this->selectedDays.count(); i++){
		const QList<int>& days=selectedDays.at(i);
		const QList<int>& hours=selectedHours.at(i);

		QString timeslots=QString("");
		for(int j=0; j<days.count(); j++)
			timeslots+=r.daysOfTheWeek[days.at(j)]+QString(" ")+r.hoursOfTheDay[hours.at(j)]+translatedCommaSpace();
		timeslots.chop(translatedCommaSpace().size());

		s+=tr("SSTS %1: %2", "The set of selected time slots number %1 is composed of the list of selected time slots %2.").arg(i+1).arg(timeslots)+translatedCommaSpace();
	}
	s.chop(translatedCommaSpace().size());
	
	return begin+s+end;
}

QString ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(showTeacherDetails);

	if(!richText){
		QString s=tr("Space constraint");s+="\n";
		s+=tr("All rooms occupy a max number of sets of time slots from a selection");s+="\n";
		s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

		s+=tr("Max number of occupied sets=%1").arg(this->maxOccupiedSets);s+="\n";

		s+=tr("Number of sets=%1").arg(this->selectedDays.count());s+="\n";
	
		for(int i=0; i<this->selectedDays.count(); i++){
			const QList<int>& days=selectedDays.at(i);
			const QList<int>& hours=selectedHours.at(i);

			QString timeslots=QString("");
			for(int j=0; j<days.count(); j++)
				timeslots+=r.daysOfTheWeek[days.at(j)]+QString(" ")+r.hoursOfTheDay[hours.at(j)]+translatedCommaSpace();
			timeslots.chop(translatedCommaSpace().size());

			s+=tr("Set of selected time slots number %1=%2", "The set of selected time slots number %1 is composed of the list of selected time slots %2.").arg(i+1).arg(timeslots)+"\n";
		}

		if(!active){
			s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			s+="\n";
		}
		if(!comments.isEmpty()){
			s+=tr("Comments=%1").arg(comments);
			s+="\n";
		}

		return s;
	}
	else{
		QString begin=tr("Space constraint");begin+="\n";
		begin+=tr("All rooms occupy a max number of sets of time slots from a selection");begin+="\n";
		begin+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));begin+="\n";

		begin+=tr("Max number of occupied sets=%1").arg(this->maxOccupiedSets);begin+="\n";

		begin+=tr("Number of sets=%1").arg(this->selectedDays.count()); begin+="\n";
		begin+=tr("Sets:", "Sets of time slots"); begin+="\n";
		
		//the Boolean is 'color'.
		QString middle=listsOfListsOfDaysAndHoursToTableOfNumbers(r, selectedDays, selectedHours, colors);

		QString end;
		end+="\n";

		if(!active){
			end+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
			end+="\n";
		}
		if(!comments.isEmpty()){
			end+=tr("Comments=%1").arg(comments);
			end+="\n";
		}

		return protect4(begin)+middle+protect4(end);
	}
}

double ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	for(int i=0; i<r.nInternalRooms; i++){
		QSet<int> occupiedSets;

		for(int q=0; q<selectedDays.count(); q++){
			const QList<int>& days=selectedDays.at(q);
			const QList<int>& hours=selectedHours.at(q);
			
			for(int j=0; j<days.count(); j++){
				int day=days.at(j);
				int hour=hours.at(j);
				
				if(roomsMatrix[i][day][hour]>0){
					assert(!occupiedSets.contains(q));
					occupiedSets.insert(q);
					break;
				}
			}
		}

		if(occupiedSets.count()>this->maxOccupiedSets){
			nbroken++;

			if(conflictsString!=nullptr){
				QString s=(tr(
				 "Space constraint rooms occupy max sets of time slots from selection broken for room %1, the room occupies %2 sets of selected time slots,"
				 " but the maximum allowed is %3.")
				 .arg(r.internalRoomsList[i]->name)
				 .arg(occupiedSets.count())
				 .arg(this->maxOccupiedSets)
				 )
				 +" "
				 +
				 (tr("This increases the conflicts total by %1.").arg(CustomFETString::numberPlusTwoDigitsPrecision(weightPercentage/100)));
				
				dl.append(s);
				cl.append(weightPercentage/100);
				
				*conflictsString+= s+"\n";
			}
		}
	}

	if(weightPercentage==100)
		assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::hasWrongDayOrHour(Rules& r)
{
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		for(int j=0; j<days.count(); j++){
			int day=days.at(j);
			int hour=hours.at(j);
			
			if(day>=r.nDaysPerWeek)
				return true;
			if(hour>=r.nHoursPerDay)
				return true;
		}
	}
	
	if(this->maxOccupiedSets > r.nDaysPerWeek*r.nHoursPerDay)
		return true;

	return false;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

bool ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	assert(selectedDays.count()==selectedHours.count());
	
	QList<QList<int>> newSelectedDays;
	QList<QList<int>> newSelectedHours;
	
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		QList<int> newDays;
		QList<int> newHours;
		
		for(int i=0; i<days.count(); i++){
			int day=days.at(i);
			int hour=hours.at(i);
			
			if(day<r.nDaysPerWeek && hour<r.nHoursPerDay){
				newDays.append(day);
				newHours.append(hour);
			}
		}
		
		newSelectedDays.append(newDays);
		newSelectedHours.append(newHours);
	}
	
	selectedDays=newSelectedDays;
	selectedHours=newSelectedHours;

	if(this->maxOccupiedSets > r.nDaysPerWeek*r.nHoursPerDay)
		this->maxOccupiedSets = r.nDaysPerWeek*r.nHoursPerDay;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);

	return true;
}

void ConstraintRoomsOccupyMaxSetsOfTimeSlotsFromSelection::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	assert(selectedDays.count()==selectedHours.count());
	
	QList<QList<int>> newSelectedDays;
	QList<QList<int>> newSelectedHours;
	
	for(int q=0; q<selectedDays.count(); q++){
		const QList<int>& days=selectedDays.at(q);
		const QList<int>& hours=selectedHours.at(q);
		
		QList<int> newDays;
		QList<int> newHours;
		
		for(int i=0; i<days.count(); i++){
			if(newExistingDaysHash.contains(days.at(i))){
				newDays.append(newExistingDaysHash.value(days.at(i)));
				newHours.append(hours.at(i));
			}
		}
		
		newSelectedDays.append(newDays);
		newSelectedHours.append(newHours);
	}
	
	selectedDays=newSelectedDays;
	selectedHours=newSelectedHours;
	
	r.internalStructureComputed=false;
	setRulesModifiedAndOtherThings(&r);
}

//2026-03-04
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::ConstraintBuildingMinActivitiesInEachAvailableTimeSlot()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_BUILDING_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT;
}

ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::ConstraintBuildingMinActivitiesInEachAvailableTimeSlot(double wp, const QString& _building, int _minActivities)
 : SpaceConstraint(wp)
 {
	this->building=_building;
	this->minActivities=_minActivities;

	this->type=CONSTRAINT_BUILDING_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);

	building_ID=r.buildingsHash.value(building, -1);
	assert(this->building_ID>=0);
	
	assert(minActivities>0);

	return true;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintBuildingMinActivitiesInEachAvailableTimeSlot>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Building>"+protect(this->building)+"</Building>\n";
	s+=IL3+"<Min_Activities>"+CustomFETString::number(this->minActivities)+"</Min_Activities>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintBuildingMinActivitiesInEachAvailableTimeSlot>\n";
	return s;
}

QString ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	//s+=tr("Exam", "Exam space constraint, meaning a space constraint designed for exams timetables");s+=QString(": ");
	s+=tr("Building min activities in each available time slot");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("B:%1", "Building").arg(this->building);s+=translatedCommaSpace();
	s+=tr("mA:%1", "Minimum number of activities").arg(this->minActivities);

	return begin+s+end;
}

QString ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	//QString s=tr("Exam space constraint", "A space constraint designed for exams timetables");s+="\n";
	QString s=tr("Space constraint");s+="\n";
	s+=tr("A building has a minimum number of activities in each available time slot");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Building=%1").arg(this->building);s+="\n";
	s+=tr("Minimum number of activities=%1").arg(this->minActivities);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;
	int b=this->building_ID;
	
	for(int d=0; d<r.nDaysPerWeek; d++){
		for(int h=0; h<r.nHoursPerDay; h++){
			if(!breakDayHour[d][h] && !buildingNotAvailableDayHour[b][d][h]){
				int rm;
				int cnt=0;
				
				for(rm=0; rm<r.nInternalRooms; rm++){
					if(r.internalRoomsList[rm]->buildingIndex==b){
						if(roomsMatrix[rm][d][h]>0){
							cnt++;
						}
					}
				}
				if(cnt < this->minActivities){
					int nWrong=this->minActivities-cnt;
					nbroken+=nWrong;

					if(conflictsString!=nullptr){
						QString s=(tr(
						 "Space constraint building min activities in each available time slot broken for building %1, time slot's day %2, time slot's hour %3.")
						 .arg(r.internalBuildingsList[b]->name)
						 .arg(r.daysOfTheWeek[d])
						 .arg(r.hoursOfTheDay[h])
						 )
						 +" "
						 +
						 (tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(nWrong*weightPercentage/100)));
						
						dl.append(s);
						cl.append(weightPercentage/100);
						
						*conflictsString+= s+"\n";
					}
				}
			}
		}
	}

	if(weightPercentage==100)
		if(c.nPlacedActivities==r.nInternalActivities)
			assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t)

	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::isRelatedToBuilding(const QString& b)
{
	return this->building==b;
}

int ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::categoryOfSpaceConstraint()
{
	return IS_BUILDING_SPACE_CONSTRAINT;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return false;
}

bool ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);
	
	return true;
}

void ConstraintBuildingMinActivitiesInEachAvailableTimeSlot::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_BUILDINGS_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT;
}

ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot(double wp, int _minActivities)
 : SpaceConstraint(wp)
 {
	this->type=CONSTRAINT_BUILDINGS_MIN_ACTIVITIES_IN_EACH_AVAILABLE_TIME_SLOT;
	
	this->minActivities=_minActivities;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::computeInternalStructure(QWidget* parent, Rules& r)
{
	Q_UNUSED(parent);
	Q_UNUSED(r);

	assert(minActivities>0);

	return true;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	return false;
}

QString ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(this->weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Min_Activities>"+CustomFETString::number(this->minActivities)+"</Min_Activities>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot>\n";
	return s;
}

QString ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";
	
	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);
	
	QString s;
	//s+=tr("Exam", "Exam space constraint, meaning a space constraint designed for exams timetables");s+=QString(": ");
	s+=tr("Buildings min activities in each available time slot");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("mA:%1", "Minimum number of activities").arg(this->minActivities);

	return begin+s+end;
}

QString ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	//QString s=tr("Exam space constraint", "A space constraint designed for exams timetables");s+="\n";
	QString s=tr("Space constraint");s+="\n";
	s+=tr("All buildings have a minimum number of activities in each available time slot");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Minimum number of activities=%1").arg(this->minActivities);s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

double ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::fitness(Solution& c, Rules& r, QList<double>& cl, QList<QString>& dl, FakeString* conflictsString)
{
	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	//int b=this->building_ID;
	for(int b=0; b<r.nInternalBuildings; b++){
		for(int d=0; d<r.nDaysPerWeek; d++){
			for(int h=0; h<r.nHoursPerDay; h++){
				if(!breakDayHour[d][h] && !buildingNotAvailableDayHour[b][d][h]){
					int rm;
					int cnt=0;
					
					for(rm=0; rm<r.nInternalRooms; rm++){
						if(r.internalRoomsList[rm]->buildingIndex==b){
							if(roomsMatrix[rm][d][h]>0){
								cnt++;
							}
						}
					}
					if(cnt < this->minActivities){
						int nWrong=this->minActivities-cnt;
						nbroken+=nWrong;

						if(conflictsString!=nullptr){
							QString s=(tr(
							 "Space constraint buildings min activities in each available time slot broken for building %1, time slot's day %2, time slot's hour %3.")
							 .arg(r.internalBuildingsList[b]->name)
							 .arg(r.daysOfTheWeek[d])
							 .arg(r.hoursOfTheDay[h])
							 )
							 +" "
							 +
							 (tr("This increases the conflicts total by %1").arg(CustomFETString::numberPlusTwoDigitsPrecision(nWrong*weightPercentage/100)));
							
							dl.append(s);
							cl.append(weightPercentage/100);
							
							*conflictsString+= s+"\n";
						}
					}
				}
			}
		}
	}

	if(weightPercentage==100)
		if(c.nPlacedActivities==r.nInternalActivities)
			assert(nbroken==0);
	return weightPercentage/100 * nbroken;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t)

	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return true;
}

int ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::categoryOfSpaceConstraint()
{
	return IS_BUILDING_SPACE_CONSTRAINT;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return false;
}

bool ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::repairWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);
	assert(0);
	
	return true;
}

void ConstraintBuildingsMinActivitiesInEachAvailableTimeSlot::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomMaxActivitiesPerTeacher::ConstraintRoomMaxActivitiesPerTeacher()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITIES_PER_TEACHER;
}

ConstraintRoomMaxActivitiesPerTeacher::ConstraintRoomMaxActivitiesPerTeacher(double wp, const QString& rn, int mapt, bool ksriab)
	: SpaceConstraint(wp)
{
	this->room=rn;
	this->maxActivitiesPerTeacher=mapt;
	this->keepSameRoomInABuilding=ksriab;
	this->type=CONSTRAINT_ROOM_MAX_ACTIVITIES_PER_TEACHER;
}

bool ConstraintRoomMaxActivitiesPerTeacher::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintRoomMaxActivitiesPerTeacher::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomMaxActivitiesPerTeacher>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Max_Activities_Per_Teacher>"+QString::number(this->maxActivitiesPerTeacher)+"</Max_Activities_Per_Teacher>\n";

	s+=IL3+"<Keep_Same_Room_In_A_Building>"+trueFalse(this->keepSameRoomInABuilding)+"</Keep_Same_Room_In_A_Building>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomMaxActivitiesPerTeacher>\n";
	return s;
}

QString ConstraintRoomMaxActivitiesPerTeacher::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=QString("");
	//s+=tr("Exam", "Exam space constraint, meaning a space constraint designed for exams timetables");s+=QString(": ");
	s+=tr("Room max activities per teacher", "A room respects a maximum number of activities per teacher.");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	s+=tr("MAPT:%1", "Max activities per teacher").arg(this->maxActivitiesPerTeacher);s+=translatedCommaSpace();
	s+=tr("KSRIAB:%1", "Keep same room in a building").arg(yesNoTranslated(this->keepSameRoomInABuilding));

	return begin+s+end;
}

QString ConstraintRoomMaxActivitiesPerTeacher::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	//QString s=tr("Exam space constraint", "A space constraint designed for exams timetables");s+="\n";
	QString s=tr("Space constraint");s+="\n";
	s+=tr("Room max activities per teacher", "A room respects a maximum number of activities per teacher.");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Room=%1").arg(this->room);s+="\n";

	s+=tr("Max activities per teacher=%1").arg(this->maxActivitiesPerTeacher);
	s+="\n";

	s+=tr("Keep same room in a building=%1").arg(yesNoTranslated(this->keepSameRoomInABuilding));
	s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

bool ConstraintRoomMaxActivitiesPerTeacher::computeInternalStructure(QWidget* parent, Rules& r){
	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint room max activities per teacher is wrong because it refers to nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	assert(this->room_ID>=0);
	
	return true;
}

double ConstraintRoomMaxActivitiesPerTeacher::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(r);
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	QHash<int, int> teacherRoomHash;
	QSet<int> teachersWithThisRoom;

	for(int i=0; i<r.nInternalActivities; i++){
		if(c.rooms[i]!=UNALLOCATED_SPACE && c.rooms[i]!=UNSPECIFIED_ROOM){
			if(c.rooms[i]==this->room_ID){
				for(int tch : std::as_const(r.internalActivitiesList[i].iTeachersList)){
					teachersWithThisRoom.insert(tch);
				}
			}
		}
	}
	
	QHash<int, int> teachersAppearances;

	for(int i=0; i<r.nInternalActivities; i++){
		if(c.rooms[i]!=UNALLOCATED_SPACE && c.rooms[i]!=UNSPECIFIED_ROOM){
			for(int tch : std::as_const(r.internalActivitiesList[i].iTeachersList)){
				if(c.rooms[i]==this->room_ID){
					int n=teachersAppearances.value(tch, 0);
					n++;
					teachersAppearances.insert(tch, n);
				}

				if(this->keepSameRoomInABuilding
				 && r.internalRoomsList[this->room_ID]->buildingIndex>=0
				 && r.internalRoomsList[c.rooms[i]]->buildingIndex>=0
				 && r.internalRoomsList[this->room_ID]->buildingIndex==r.internalRoomsList[c.rooms[i]]->buildingIndex
				 && teachersWithThisRoom.contains(tch)){
					int teacherRoom=c.rooms[i];
					int oldRoom=teacherRoomHash.value(tch, -1);
					if(oldRoom==-1)
						teacherRoomHash.insert(tch, teacherRoom);
					else if(oldRoom!=teacherRoom)
						nbroken++;
				}
			}
		}
	}
	for(QHash<int, int>::const_iterator it=teachersAppearances.constBegin(); it!=teachersAppearances.constEnd(); it++)
		if(it.value() > this->maxActivitiesPerTeacher)
			nbroken++;

	if(nbroken>0){
		if(conflictsString!=nullptr){
			QString s=tr("Space constraint %1 broken - this should not happen, as this kind of constraint should "
			 "have only 100.0% weight. Please report error!").arg(this->getDescription(r));
			
			dl.append(s);
			cl.append(nbroken*weightPercentage/100.0);
			
			*conflictsString+= s+"\n";
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintRoomMaxActivitiesPerTeacher::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomMaxActivitiesPerTeacher::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomMaxActivitiesPerTeacher::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintRoomMaxActivitiesPerTeacher::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomMaxActivitiesPerTeacher::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

void ConstraintRoomMaxActivitiesPerTeacher::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintRoomsMaxActivitiesPerTeacher::ConstraintRoomsMaxActivitiesPerTeacher()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITIES_PER_TEACHER;
}

ConstraintRoomsMaxActivitiesPerTeacher::ConstraintRoomsMaxActivitiesPerTeacher(double wp, int mapt, bool ksriab)
	: SpaceConstraint(wp)
{
	this->maxActivitiesPerTeacher=mapt;
	this->keepSameRoomInABuilding=ksriab;
	this->type=CONSTRAINT_ROOMS_MAX_ACTIVITIES_PER_TEACHER;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintRoomsMaxActivitiesPerTeacher::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintRoomsMaxActivitiesPerTeacher>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";

	s+=IL3+"<Max_Activities_Per_Teacher>"+QString::number(this->maxActivitiesPerTeacher)+"</Max_Activities_Per_Teacher>\n";

	s+=IL3+"<Keep_Same_Room_In_A_Building>"+trueFalse(this->keepSameRoomInABuilding)+"</Keep_Same_Room_In_A_Building>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintRoomsMaxActivitiesPerTeacher>\n";
	return s;
}

QString ConstraintRoomsMaxActivitiesPerTeacher::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=QString("");
	//s+=tr("Exam", "Exam space constraint, meaning a space constraint designed for exams timetables");s+=QString(": ");
	s+=tr("Rooms max activities per teacher", "All rooms respect a maximum number of activities per teacher.");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();

	s+=tr("MAPT:%1", "Max activities per teacher").arg(this->maxActivitiesPerTeacher);s+=translatedCommaSpace();
	s+=tr("KSRIAB:%1", "Keep same room in a building").arg(yesNoTranslated(this->keepSameRoomInABuilding));

	return begin+s+end;
}

QString ConstraintRoomsMaxActivitiesPerTeacher::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	//QString s=tr("Exam space constraint", "A space constraint designed for exams timetables");s+="\n";
	QString s=tr("Space constraint");s+="\n";
	s+=tr("Rooms max activities per teacher", "All rooms respect a maximum number of activities per teacher.");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";

	s+=tr("Max activities per teacher=%1").arg(this->maxActivitiesPerTeacher);
	s+="\n";

	s+=tr("Keep same room in a building=%1").arg(yesNoTranslated(this->keepSameRoomInABuilding));
	s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::computeInternalStructure(QWidget* parent, Rules& r){
	Q_UNUSED(parent);
	Q_UNUSED(r);
	
	return true;
}

double ConstraintRoomsMaxActivitiesPerTeacher::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(r);
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	QHash<int, QSet<int>> activitiesForRoom;
	for(int i=0; i<r.nInternalActivities; i++){
		if(c.rooms[i]!=UNALLOCATED_SPACE && c.rooms[i]!=UNSPECIFIED_ROOM){
			int rm=c.rooms[i];
			QSet<int> ts=activitiesForRoom.value(rm, QSet<int>());
			ts.insert(i);
			activitiesForRoom.insert(rm, ts);
		}
	}
	
	QHash<QPair<int, int>, int> teacherBuildingRoomHash;
	
	for(int rm=0; rm<r.nInternalRooms; rm++){
		QHash<int, int> teachersAppearances;
		const QSet<int>& ts=activitiesForRoom.value(rm, QSet<int>());
		for(int i : std::as_const(ts)){
			assert(c.rooms[i]==rm);
			for(int tch : std::as_const(r.internalActivitiesList[i].iTeachersList)){
				int n=teachersAppearances.value(tch, 0);
				n++;
				teachersAppearances.insert(tch, n);

				if(this->keepSameRoomInABuilding && r.internalRoomsList[rm]->buildingIndex>=0){
					int teacherBuilding=r.internalRoomsList[rm]->buildingIndex;
					int oldRoom=teacherBuildingRoomHash.value(QPair<int, int>(tch, teacherBuilding), -1);
					if(oldRoom==-1)
						teacherBuildingRoomHash.insert(QPair<int, int>(tch, teacherBuilding), rm);
					else if(oldRoom!=rm)
						nbroken++;
				}
			}
		}
		for(QHash<int, int>::const_iterator it=teachersAppearances.constBegin(); it!=teachersAppearances.constEnd(); it++)
			if(it.value() > this->maxActivitiesPerTeacher)
				nbroken++;
	}
	
	if(nbroken>0){
		if(conflictsString!=nullptr){
			QString s=tr("Space constraint %1 broken - this should not happen, as this kind of constraint should "
			 "have only 100.0% weight. Please report error!").arg(this->getDescription(r));
			
			dl.append(s);
			cl.append(nbroken*weightPercentage/100.0);
			
			*conflictsString+= s+"\n";
		}
	}
	
	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToTeacher(const QString& t)
{
	Q_UNUSED(t);

	return false;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToRoom(const QString& r)
{
	Q_UNUSED(r);

	return true;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintRoomsMaxActivitiesPerTeacher::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintRoomsMaxActivitiesPerTeacher::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

void ConstraintRoomsMaxActivitiesPerTeacher::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

ConstraintTeacherMaxActivitiesInRoom::ConstraintTeacherMaxActivitiesInRoom()
	: SpaceConstraint()
{
	this->type=CONSTRAINT_TEACHER_MAX_ACTIVITIES_IN_ROOM;
}

ConstraintTeacherMaxActivitiesInRoom::ConstraintTeacherMaxActivitiesInRoom(double wp, const QString& t, const QString& r, int mair, bool ksriab)
	: SpaceConstraint(wp)
{
	this->teacherName=t;
	this->room=r;
	this->maxActivitiesInRoom=mair;
	this->keepSameRoomInABuilding=ksriab;
	this->type=CONSTRAINT_TEACHER_MAX_ACTIVITIES_IN_ROOM;
}

bool ConstraintTeacherMaxActivitiesInRoom::hasInactiveActivities(Rules& r)
{
	Q_UNUSED(r);
	
	return false;
}

QString ConstraintTeacherMaxActivitiesInRoom::getXmlDescription(Rules& r)
{
	Q_UNUSED(r);

	QString s=IL2+"<ConstraintTeacherMaxActivitiesInRoom>\n";
	s+=IL3+"<Weight_Percentage>"+CustomFETString::number(weightPercentage)+"</Weight_Percentage>\n";
	s+=IL3+"<Teacher>"+protect(this->teacherName)+"</Teacher>\n";
	s+=IL3+"<Room>"+protect(this->room)+"</Room>\n";

	s+=IL3+"<Max_Activities_In_Room>"+QString::number(this->maxActivitiesInRoom)+"</Max_Activities_In_Room>\n";

	s+=IL3+"<Keep_Same_Room_In_A_Building>"+trueFalse(this->keepSameRoomInABuilding)+"</Keep_Same_Room_In_A_Building>\n";

	s+=IL3+"<Active>"+trueFalse(active)+"</Active>\n";
	s+=IL3+"<Comments>"+protect(comments)+"</Comments>\n";
	s+=IL2+"</ConstraintTeacherMaxActivitiesInRoom>\n";
	return s;
}

QString ConstraintTeacherMaxActivitiesInRoom::getDescription(Rules& r)
{
	Q_UNUSED(r);

	QString begin=QString("");
	if(!active)
		begin="✗ - ";

	QString end=QString("");
	if(!comments.isEmpty())
		end=translatedCommaSpace()+tr("C: %1", "Comments").arg(comments);

	QString s=QString("");
	//s+=tr("Exam", "Exam space constraint, meaning a space constraint designed for exams timetables");s+=QString(": ");
	s+=tr("Teacher max activities in room", "A specified teacher has a maximum number of activities in a specified room.");s+=translatedCommaSpace();
	s+=tr("WP:%1%", "Weight percentage").arg(CustomFETString::number(this->weightPercentage));s+=translatedCommaSpace();
	s+=tr("T:%1", "Teacher").arg(this->teacherName);s+=translatedCommaSpace();
	s+=tr("R:%1", "Room").arg(this->room);s+=translatedCommaSpace();

	s+=tr("MAIR:%1", "Max activities in room").arg(this->maxActivitiesInRoom);s+=translatedCommaSpace();
	s+=tr("KSRIAB:%1", "Keep same room in a building").arg(yesNoTranslated(this->keepSameRoomInABuilding));

	return begin+s+end;
}

QString ConstraintTeacherMaxActivitiesInRoom::getDetailedDescription(Rules& r, bool richText, bool colors, bool showTeacherDetails)
{
	Q_UNUSED(r);
	Q_UNUSED(colors);
	Q_UNUSED(showTeacherDetails);

	//QString s=tr("Exam space constraint", "A space constraint designed for exams timetables");s+="\n";
	QString s=tr("Space constraint");s+="\n";
	s+=tr("Teacher max activities in room", "A specified teacher has a maximum number of activities in a specified room.");s+="\n";
	s+=tr("Weight (percentage)=%1%").arg(CustomFETString::number(this->weightPercentage));s+="\n";
	s+=tr("Teacher=%1").arg(this->teacherName);s+="\n";
	s+=tr("Room=%1").arg(this->room);s+="\n";

	s+=tr("Max activities in room=%1").arg(this->maxActivitiesInRoom);
	s+="\n";

	s+=tr("Keep same room in a building=%1").arg(yesNoTranslated(this->keepSameRoomInABuilding));
	s+="\n";

	if(!active){
		s+=tr("Active space constraint=%1", "Represents a yes/no value, if a space constraint is active or not, %1 is yes or no").arg(yesNoTranslated(active));
		s+="\n";
	}
	if(!comments.isEmpty()){
		s+=tr("Comments=%1").arg(comments);
		s+="\n";
	}

	return richText?protect4(s):s;
}

bool ConstraintTeacherMaxActivitiesInRoom::computeInternalStructure(QWidget* parent, Rules& r){
	teacher_ID=r.teachersHash.value(teacherName, -1);
	if(this->teacher_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max activities in room is wrong because it refers to nonexistent teacher."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	//this->room_ID=r.searchRoom(this->room);
	room_ID=r.roomsHash.value(room, -1);
	if(this->room_ID<0){
		SpaceConstraintIrreconcilableMessage::warning(parent, tr("FET warning"),
		 tr("Constraint teacher max activities in room is wrong because it refers to nonexistent room."
		 " Please correct it (removing it might be a solution). Please report potential bug. Constraint is:\n%1").arg(this->getDetailedDescription(r)));
		
		return false;
	}

	assert(this->room_ID>=0);
	
	return true;
}

double ConstraintTeacherMaxActivitiesInRoom::fitness(
	Solution& c,
	Rules& r,
	QList<double>& cl,
	QList<QString>& dl,
	FakeString* conflictsString)
{
	Q_UNUSED(r);
	Q_UNUSED(cl);
	Q_UNUSED(dl);
	Q_UNUSED(conflictsString);

	//if the matrix roomsMatrix is already calculated, do not calculate it again!
	if(!c.roomsMatrixReady){
		c.roomsMatrixReady=true;
		rooms_conflicts = c.getRoomsMatrix(r, roomsMatrix);

		c.changedForMatrixCalculationRooms=false;
	}

	int nbroken=0;

	bool usedRoom=false;
	for(int i=0; i<r.nInternalActivities; i++)
		if(r.internalActivitiesList[i].iTeachersSet.contains(this->teacher_ID))
			if(c.rooms[i]!=UNALLOCATED_SPACE && c.rooms[i]!=UNSPECIFIED_ROOM)
				if(c.rooms[i]==this->room_ID)
					usedRoom=true;

	int ta=0;
	for(int i=0; i<r.nInternalActivities; i++){
		if(r.internalActivitiesList[i].iTeachersSet.contains(this->teacher_ID)){
			if(c.rooms[i]!=UNALLOCATED_SPACE && c.rooms[i]!=UNSPECIFIED_ROOM){
				if(c.rooms[i]==this->room_ID){
					ta++;
				}
				else{
					if(this->keepSameRoomInABuilding
					 && r.internalRoomsList[this->room_ID]->buildingIndex>=0
					 && r.internalRoomsList[c.rooms[i]]->buildingIndex>=0
					 && r.internalRoomsList[this->room_ID]->buildingIndex==r.internalRoomsList[c.rooms[i]]->buildingIndex){
						if(usedRoom)
							nbroken++;
					}
				}
			}
		}
	}

	if(ta>this->maxActivitiesInRoom)
		nbroken++;

	if(nbroken>0){
		if(conflictsString!=nullptr){
			QString s=tr("Space constraint %1 broken - this should not happen, as this kind of constraint should "
			 "have only 100.0% weight. Please report error!").arg(this->getDescription(r));
			
			dl.append(s);
			cl.append(nbroken*weightPercentage/100.0);
			
			*conflictsString+= s+"\n";
		}
	}

	if(this->weightPercentage==100)
		assert(nbroken==0);

	return weightPercentage/100 * nbroken;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToActivity(Rules& r, int aid)
{
	Q_UNUSED(r);
	Q_UNUSED(aid);

	return false;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToTeacher(const QString& t)
{
	return teacherName==t;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToSubject(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToActivityTag(const QString& s)
{
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToStudentsSet(Rules& r, const QString& s)
{
	Q_UNUSED(r);
	Q_UNUSED(s);

	return false;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToRoom(const QString& r)
{
	return this->room==r;
}

bool ConstraintTeacherMaxActivitiesInRoom::isRelatedToBuilding(const QString& b)
{
	Q_UNUSED(b);

	return false;
}

int ConstraintTeacherMaxActivitiesInRoom::categoryOfSpaceConstraint()
{
	return IS_ROOM_SPACE_CONSTRAINT;
}

bool ConstraintTeacherMaxActivitiesInRoom::hasWrongDayOrHour(Rules& r)
{
	Q_UNUSED(r);

	return false;
}

bool ConstraintTeacherMaxActivitiesInRoom::canRepairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));

	return true;
}

bool ConstraintTeacherMaxActivitiesInRoom::repairWrongDayOrHour(Rules& r)
{
	assert(hasWrongDayOrHour(r));
	
	return true;
}

void ConstraintTeacherMaxActivitiesInRoom::updateConstraintsForNewDays(Rules& r, const QHash<int, int>& newExistingDaysHash)
{
	Q_UNUSED(r);
	Q_UNUSED(newExistingDaysHash);
}
