/* a reference-counting garbage collector in c++
 * 
 * core idea: 
 *
 * - each new object allocated maintains a reference count attribute
 * - when an object is deallocated, each "parent" object referenced by the object is decremented by 1
 * - if any object's counter = 0, that object is deallocated
 *
 * */
