/**
 * @Author Ashutosh Tiwari
 * @brief  Definition class of doubly linked list.
 * @details 
 * This file has implementation of the methods as 
 * declared in dll.h (doubly linked list header file)
 */

#include "dll.h"

/**
 * @brief node class constructor definition.
 * @details
 * node class constructor implementation to initialize
 * data member of this class when the object of this class 
 * will be created.
 */

node::node(int data) : data{data}, next{nullptr}, prev{nullptr} {} 


/**
 * @brief node class destructor definition.
 * @details
 * node class destructor implementation to clean up
 * when node object is destroyed.
 */
node::~node() {
    // Nothing special needed for simple int data
    // Compiler handles basic cleanup automatically
}

/**
 * @brief dll class constructor definition.
 * @details
 * dll class constructor implementation to initialize
 * data member of this class when the object of this class 
 * will be created.
 */

dll::dll(): head{nullptr} {} 

/**
   * @brief dll class copy  constructor definition.
   * @details
   * dll class constructor implementation to initialize
   * data member of other class via copy mechanism. 
   */

dll::dll(const dll& dll_other): head{nullptr} {

    // deepcopy -> new memory allocation
    node *curr = dll_other.head;
    while(curr){
        set_tail(curr->data);
        curr = curr->next;

    }  
}


/**
   * @brief dll class move  constructor definition.
   * @details
   * dll class constructor implementation to move the ownership of 
   * this class object to other object of the same class. 
   */

dll::dll(dll&& other)noexcept: head {other.head} {
    other.head = nullptr;
}


/**
 * @brief dll move assignment operator definition.
 * @param other - rvalue reference to another dll object
 * @return reference to current object (*this)
 * @details
 * Moves resources from temporary dll object efficiently without copying.
 * Ensures self-assignment safety and proper cleanup.
 */

dll& dll::operator=(dll&& other) noexcept {
    // Self-assignment check (though unlikely with move semantics)
    if (this == &other) {
        return *this;
    }
    
    // Clean up current resources
    while (head) {
        delete_head();
    }
    
    // Transfer ownership from other
    head = other.head;
    other.head = nullptr;  // Leave other in valid but empty state
    
    return *this;
}


/**
 * @brief dll assignment operator definition.
 * @param other - const reference to another dll object
 * @return reference to current object (*this)
 * @details
 * Deep copy assignment with proper memory management
 */


dll& dll::operator=(const dll& other) {
    // Self-assignment check
    if(this == &other) {
        return *this;
    }

    // Step 1: Clear current list (prevent memory leak)
    while(head) {
        delete_head();
    }

    // Step 2: Deep copy from other
    if(other.head) {
        node* curr = other.head;
        while(curr) {
            set_tail(curr->data);  // Create NEW nodes
            curr = curr->next;
        }
    }

    return *this;  // Return reference to current object
}


/**
 * @brief dll class destructor definition.
 * @details
 * dll class destructor implementation to release the memory of
 * data member of this class when the object of this class 
 * will be destroyed.
 */

dll::~dll(){
    while(head){
        delete_head();
      }
    std::cout<<"linked list object is going out of scope!!"<<std::endl;
}


/**
 * @brief print_list method definition.
 * @param No parameters
 * @return returns SUCCESS after sccessfully printing the 
 * list elements, else returns EMPTY list if list is empty.
 * @details
 * This function prints the all the list elements.
 */

ll_utility dll::print_list() const{
    if(!head){
        return ll_utility::EMPTY_LIST;
    }
    node *curr = head;
    while(curr){
        std::cout<<curr->data<<" -> ";
        curr = curr->next;
    }
    std::cout<<std::endl;
    return ll_utility::SUCCESS;
}


/**
 * @brief set head  method definition.
 * @param val -> (int) 
 * @return returns SUCCESS after sccessfully setting the head node 
 * else returns corresponding error based on scenarios. 
 * @details
 * This function sets the head (first node of the list).
 */

 ll_utility  dll::set_head(const int val){
     node *newnode = new node(val);
     // edge conditions 
     if(!head){
         head = newnode;
         return ll_utility::SUCCESS;
    } 
      head->prev = newnode;
      newnode->next = head;
      head = newnode;
      return ll_utility::SUCCESS;
 }
  

/**
 * @brief set tail method definition.
 * @param val -> (int) 
 * @return returns SUCCESS after sccessfully setting the tail node 
 * else returns corresponding error based on scenarios. 
 * @details
 * This function sets the tail (add node in the end).
 */

 ll_utility dll::set_tail(const int val){
    try {
        node *newnode = new node(val);  // Inside try block
        
        if(!head){
            head = newnode;
            return ll_utility::SUCCESS;
        }

        node *curr = head;
        while(curr->next){
            curr = curr->next;
        }
        newnode->prev = curr;
        curr->next = newnode;
        return ll_utility::SUCCESS;
        
    } catch(const std::bad_alloc&) {
        return ll_utility::MEMORY_ALLOCATION_FAILED;
    }
}
         
/**
   * @brief set nth node  method definition.
   * @param val -> (int) 
   * @return returns SUCCESS after sccessfully setting the nth node 
   * else returns corresponding error based on scenarios. 
   * @details
   * This function sets the nth node (add node in the end).
   */



ll_utility dll::set_nth_node(const int pos, const int val){
    if(pos < 0) return ll_utility::INVALID_INPUT;

    if(pos == 0 || !head){
        return set_head(val);
    }

    // Count nodes first
    size_t total_nodes;
    if(node_count(&total_nodes) == ll_utility::EMPTY_LIST){
        return set_head(val);
    }

    if(pos >= static_cast<int>(total_nodes)){
        return set_tail(val);  // End mein add kar do
    }

    // Proper insertion logic
    node* curr = head;
    for(int i = 0; i < pos-1; ++i){
        curr = curr->next;
    }

    node* newnode = new node(val);
    node* next_node = curr->next;

    // Links update karo properly
    curr->next = newnode;
    newnode->prev = curr;
    newnode->next = next_node;
    if(next_node) next_node->prev = newnode;

    return ll_utility::SUCCESS;
}



/**
     * @brief count  node  method definition.
     * @param None
     * @return returns SUCCESS after sccessfully counting the nodes
     * else returns corresponding error based on scenarios.
     * @details
     * This function counts the nodes (add node in the end).
     */


ll_utility dll::node_count(size_t* len){
    if(!head){
        return ll_utility::EMPTY_LIST;
    }
    size_t count = 0;
    node *curr = head;
    while(curr){
       count++;
       curr = curr->next;
    }
    if(len){
        *len = count;
        return ll_utility::SUCCESS;
       }
    return ll_utility::DANGLING_POINTER;
 
}


/**
  * @brief delete head  node  method definition.
  * @param None
  * @return returns SUCCESS after sccessfully deleting the node
  * else returns corresponding error based on scenarios.
  * @details
  * This function delete the head node (first node).
  */

ll_utility dll::delete_head(){
    if(!head){
        return ll_utility::EMPTY_LIST;
    }

    if(head->next == nullptr){
        node *temp = head;
        head = nullptr;
        delete temp;
        temp = nullptr;
        return ll_utility::SUCCESS;
    }

    node *temp = head;
    head = head->next;
    head->prev = nullptr;
    temp->next = nullptr;
    delete temp;
    temp = nullptr;
    return ll_utility::SUCCESS;
 }

/**
 * @brief delete tail  method definition.
 * @param None
 * @return returns SUCCESS after sccessfully deleteing the tail  node
 * else returns corresponding error based on scenarios.
 * @details
 * This function delete the last node (delete node in the end).
 */

ll_utility dll::delete_tail(){
    if(!head){
        return ll_utility::EMPTY_LIST;
    }

    if(head->next == nullptr){
        return delete_head();
    }
   node *curr = head;
   while(curr->next->next){
       curr = curr->next;
   }
   node *temp = curr->next;
   if(curr->next){
 
       curr->next = nullptr;
       temp->prev = nullptr;
   }

   delete temp;
   temp = nullptr;
   return ll_utility::SUCCESS;
 }


/**
   * @brief delete nth node  method definition.
   * @param None
   * @return returns SUCCESS after sccessfully deleteing the nth  node
   * else returns corresponding error based on scenarios.
   * @details
   * This function delete the nth  node (delete node in the end).
   */

ll_utility dll::delete_nth_node(const int pos){
    if(!head ){
        return ll_utility::EMPTY_LIST;
   } 

    if(pos < 0){
        return ll_utility::INVALID_INPUT;
    }

    if(pos == 0){
        return delete_head();
    }
  
     size_t total_node;
     if(node_count(&total_node) == ll_utility::SUCCESS){
         if(pos > static_cast<int>(total_node)){
             return ll_utility::INVALID_INPUT;
         }
         else {
             if(pos  == static_cast<int>(total_node - 1)){
                 return delete_tail();
              }
        }
     }

     node *curr = head;
     for(int i = 0; i<pos -1; i++){
         curr = curr->next;
     }

     node *temp = curr->next;

     if(temp){
         curr->next = temp->next;
         if(temp->next){
             temp->next->prev = curr;
     }
 }
     temp->next = nullptr;
     temp->prev = nullptr;
     delete temp;
     temp = nullptr;
     return ll_utility::SUCCESS;
  }
     
