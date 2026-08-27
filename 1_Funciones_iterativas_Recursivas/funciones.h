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

    int sumaIterativa(int n){
        int res = 0;

        for(int i =1; i<=n; i++){
            res += i;
        }

        return res;

    }

    int sumaRecursiva(int n){
        return 1;
    }

    int sumaDirecta(int n){
        return 1;
    }
    
};





#endif 




