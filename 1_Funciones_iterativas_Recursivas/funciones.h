/*
 * funciones.h
 *
 *  Created on: 25/08/2026
 *      Author: Alfonso Carranza Bassoco
 */

#ifndef FUNCIONES_H_
#define FUNCIONES_H_

#include <iostream>

class Funciones{

public:

    long sumaIterativa(int n){
        long res = 0;

        for(long i =1; i<=n; i++){
            res += i;
        }

        return res;
    }

    long sumaRecursiva(int n){
        if(n == 0) return 0;
        if(n == 1) return 1;

        return n + sumaRecursiva(n-1);
    }

    long sumaDirecta(int n){
        return ((long)n*(n+1))/2;
    }
    
};


#endif 




