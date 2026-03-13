#pragma once

/**
 * IdGenerator
 * ¼òµ¥IDÉú³ÉÆ÷
 */
class IdGenerator
{
public:

    static int next()
    {
        static int id = 1;
        return id++;
    }
};