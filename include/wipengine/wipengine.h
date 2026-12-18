/*
 * interface.hpp:
 *      header file for interface.cpp.
 *
 */

/*
 *      Copyright (C) 2000-2001 Teemu Ahola.
 *      This program is free software; you can redistribute it and/or modify
 *      it under the terms of the GNU General Public License as published by
 *      the Free Software Foundation, in version 2 as it comes in the COPYING
 *      file of this distribution.
 *      This program is distributed in the hope that it will be useful,
 *      but WITHOUT ANY WARRANTY; without even the implied warranty of
 *      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *      GNU General Public License for more details.
 */

#ifndef _INTERFACE_HPP_
#define _INTERFACE_HPP_

/*
 *  Call-back typedefs
 */
//typedef int ()(short, short, WIFileHeader*);

/*
 *@@WipEngine:
 *  this is the main interface class and a front-end should use this class
 *  when using the WicPM back-end engine. This class requires some parameter
 *  in constructor which are needed when using the engine. The most important
 *  of them are pointers to call-back functions
 */
class WipEngine {

    public:
    WipEngine();
    ~WipEngine();
    Start(int);
    };



#endif


