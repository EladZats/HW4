#include "grades.h"
#include "linked-list.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

struct course {
    char *name;
    int grade;
};

struct student {
    char *name;
    int id;
    struct list *courses;
};

struct grades {
    struct list *students;
};

/* User function, clones “element” to “output”. Returns 0 on success. */
int course_clone(void *element, void **output){
    struct course *copy = malloc(sizeof(*copy));
    if (copy == NULL) {
        return 1;
    }

    const char *name =((struct course *)element)->name;
    copy->name = malloc(strlen(name) + 1);
    if (copy->name == NULL) {
        free (copy);
        return 1;
    }
    strcpy (copy->name, name);

    copy->grade = ((struct course *)element)->grade;

    *output=copy;
    return 0;
}

/* User function, destroys “element”. Always succeed */
void course_destroy(void *element){
    free (((struct course *)element)->name);
    free (element);
}

struct course *course_add (const char* name , int grade){
    struct course *new = malloc(sizeof(*new));
    if (new == NULL) {
        return NULL;
    }

    new->name = malloc(strlen(name) + 1);
    if (new->name == NULL) {
        free (new);
        return NULL;
    }
    strcpy (new->name, name);

    new->grade = grade;

    return new;
}

/* User function, clones “element” to “output”. Returns 0 on success. */
int student_clone(void *element, void **output){
    struct student *copy = malloc(sizeof(*copy));
    if (copy == NULL) {
        return 1;
    }

    const char *name =((struct student *)element)->name;
    copy->name = malloc(strlen(name) + 1);
    if (copy->name == NULL) {
        free (copy);
        return 1;
    }
    strcpy (copy->name, name);

    copy->courses = list_init(course_clone, course_destroy);
    if (copy->courses == NULL) {
        free (copy->name);
        free (copy);
        return 1;
    }
    struct iterator *it = list_begin(((struct student *)element)->courses);
    while (it != NULL){
        if (list_push_back(copy->courses,list_get(it))){
            free (copy->name);
            list_destroy(copy->courses);
            free (copy);
            return 1;
        }
        it=list_next(it);
    }


    copy->id = ((struct student *)element)->id;

    *output=copy;
    return 0;
}

/* User function, destroys “element”. Always succeed */
void student_destroy(void *element){
    free (((struct student *)element)->name);
    list_destroy(((struct student *)element)->courses);
    free (element);
}




struct grades* grades_init(){
    struct grades *new = malloc(sizeof(struct grades));
    if (new == NULL){
        return NULL;
    }

    new->students = list_init(student_clone,student_destroy);
    if (new->students == NULL){
        free (new);
        return NULL;
    }
    return new;
}

/**
 * @brief Destroys "grades", de-allocate all memory!
 */
void grades_destroy(struct grades *grades){
    if (grades == NULL) return;
    list_destroy(grades->students);
    free (grades);
}

/**
 * @brief Adds a student with "name" and "id" to "grades"
 * @returns 0 on success
 * @note Failes if "grades" is invalid, or a student with 
 * the same "id" already exists in "grades"
 */
int grades_add_student(struct grades *grades, const char *name, int id){
    if (grades == NULL) return 1;

    struct student *NewStudent = malloc (sizeof(struct student));
    if (NewStudent == NULL){
        return 1;
    }
    NewStudent->name = malloc(strlen(name) + 1);
    if (NewStudent->name == NULL) {
        free (NewStudent);
        return 1;
    }
    strcpy (NewStudent->name, name);
    
    struct iterator *it = list_begin(grades->students);
    while (it != NULL){
        struct student *CheckedStudent =(struct student*) list_get(it);
        if (CheckedStudent->id == id){
            free (NewStudent->name);
            free (NewStudent);
            return 1;
        }
        it=list_next(it);
    }
    NewStudent->id =id;

    NewStudent->courses = list_init(course_clone, course_destroy);
    if (NewStudent->courses == NULL) {
        free (NewStudent->name);
        free (NewStudent);
        return 1;
    }

    int ReturnVal = list_push_back(grades->students,NewStudent);
    student_destroy(NewStudent);    
    return ReturnVal;
}

/**
 * @brief Adds a course with "name" and "grade" to the student with "id"
 * @return 0 on success
 * @note Failes if "grades" is invalid, if a student with "id" does not exist
 * in "grades", if the student already has a course with "name", or if "grade"
 * is not between 0 to 100.
 */
int grades_add_grade(struct grades *grades,const char *name,
    int id,int grade){
    if (grade<0 || grade> 100) return 1;
    if (grades == NULL) return 1; 
    struct course *NewGrade = course_add(name,grade);
    if (NewGrade == NULL) return 1;
    
    struct iterator *it = list_begin(grades->students);     

    while (it != NULL){
        struct student *CheckedStudent =(struct student*) list_get(it);
        if (CheckedStudent->id == id){

            struct iterator *it2 = list_begin(CheckedStudent->courses); 
            while (it2 != NULL){
                char * CheckedName = ((struct course*)(list_get(it2)))->name;
                if (!strcmp (CheckedName,name)){
                    course_destroy(NewGrade);
                    return 1;
                }
                it2=list_next(it2);
            }

            int ReturnVal = list_push_back(CheckedStudent->courses, NewGrade);
            course_destroy(NewGrade);
            return ReturnVal;
        }
        it=list_next(it);
    }
    course_destroy(NewGrade);
    return 1;
}

/**
 * @brief Calcs the average of the student with "id" in "grades".
 * @param[out] out This method sets the variable pointed by "out" to the
 * student's name. Needs to allocate memory. The user is responsible for
 * freeing the memory.
 * @returns The average, or -1 on error
 * @note Fails if "grades" is invalid, or if a student with "id" does not exist
 * in "grades".
 * @note If the student has no courses, the average is 0.
 * @note On error, sets "out" to NULL.
 */
float grades_calc_avg(struct grades *grades, int id, char **out){
    int sum =0;
    int num =0;
    if (out == NULL) return -1;
    *out = NULL;
    if (grades == NULL) return -1; 

    struct iterator *it = list_begin(grades->students);     

    while (it != NULL){
        struct student *CheckedStudent =(struct student*) list_get(it);
        if (CheckedStudent->id == id){
            char *StudPointer = malloc (strlen (CheckedStudent->name)+1);
            if (StudPointer == NULL) return -1;
            strcpy(StudPointer,CheckedStudent->name);
            *out = StudPointer;
            struct iterator *it2 = list_begin(CheckedStudent->courses); 
            while (it2 != NULL){
                sum += ((struct course*)(list_get(it2)))->grade;
                num ++;
                it2=list_next(it2);
            }
            if (num == 0) return 0;
            return (float) (sum) /num;
        }
        it=list_next(it);
    }
    return -1;
}


int print_student (struct student *student){
    if (student == NULL) return 1; 
    printf("%s %d:", student->name, student->id);

    struct iterator *it = list_begin(student->courses); 
    while (it != NULL){
        struct course *CurCourse = ((struct course*)(list_get(it)));
        printf(" %s %d", CurCourse->name, CurCourse->grade);
        it=list_next(it);
        if (it != NULL){
            printf(",");
        }
    }
    printf("\n");
    return 0;
}

/**
 * @brief Prints the courses of the student with "id" in the following format:
 * STUDENT-NAME STUDENT-ID: COURSE-1-NAME COURSE-1-GRADE, [...]
 * @returns 0 on success
 * @note Fails if "grades" is invalid, or if a student with "id" does not exist
 * in "grades".
 * @note The courses should be printed according to the order 
 * in which they were inserted into "grades"
 */
int grades_print_student(struct grades *grades, int id){
    if (grades == NULL) return 1;

    struct iterator *it = list_begin(grades->students);     

    while (it != NULL){
        struct student *CheckedStudent =(struct student*) list_get(it);
        if (CheckedStudent->id == id){
            print_student(CheckedStudent);
            return 0;
        }
        it=list_next(it);
    }
    return -1;
}

/**
 * @brief Prints all students in "grade", in the following format:
 * STUDENT-1-NAME STUDENT-1-ID: COURSE-1-NAME COURSE-1-GRADE, [...]
 * STUDENT-2-NAME STUDENT-2-ID: COURSE-1-NAME COURSE-1-GRADE, [...]
 * @returns 0 on success
 * @note Fails if "grades" is invalid
 * @note The students should be printed according to the order 
 * in which they were inserted into "grades"
 * @note The courses should be printed according to the order 
 * in which they were inserted into "grades"
 */
int grades_print_all(struct grades *grades){
    if (grades == NULL) return 1;

    struct iterator *it = list_begin(grades->students);     

    while (it != NULL){
        print_student((struct student*) list_get(it));
        it=list_next(it);
    }
    return 0;
}