/** 
 * @Author Ashutosh Tiwari
 * @brief  Header file for doubly linked list.
 * @Day    23rd September 2025
 * @details
 * This is the header file for doubly linkedlist.
 */
#ifndef DLL_H
#define DLL_H 

#include<iostream>
#include<iomanip>
#include<cstddef>
#include "utility_methods.h"

/**
 * @class-name node 
 * @brief node class that represents node.
 * @details
 * This is the node class.A node is the basic building 
 * block of a linked list which will hold the data and 
 * address of the next node as well as previous node.
 */ 

 class node{
     public:
         int data;
         node *next;
         node *prev;

         // constructor
         node(int data);

         // destructor 
         ~node();
};

/**
 * @class-name dll (doubly linked list)
 * @brief      dll class with all its function declaration.
 * @details
 * This is the doubly linked list class.This class has all the 
 * functionality of the doubly linked list.
 */
 
 class dll{
     node *head;
     public:
         // constructor 
         dll();

         // copy constructor

         dll(const dll& dll_other);


         // assignement operator
         dll& operator=(const dll& dll_other);

         // move constructor

         dll(dll&& other)noexcept;

         // move assignment
         dll& operator=(dll&& other) noexcept; 

         // destructor 
         ~dll();

         // methods of doubly linked list.
        ll_utility print_list() const;
        ll_utility set_head(const int val);
        ll_utility set_tail(const int val);
        ll_utility set_nth_node(const int pos, const int val);
        ll_utility delete_head();
        ll_utility delete_tail();
        ll_utility delete_nth_node(const int pos);
        ll_utility  node_count(size_t* len);
};

#endif 
        
