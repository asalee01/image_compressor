/**
 * @file        threetree-private.h
 * @author      CPSC 221
 * @description Declaration of private attributes and/or functions for ThreeTree
 *
 * Add your declarations in this file. There is no need to qualify them with a class name,
 * as this file is entirely included into line 196 of threetree.h
 *
 * THIS FILE WILL BE SUBMITTED
**/

// Private helper to recurse for NumLeaves
int Recurse_NumLeaves(const Node* subroot) const;

// Private helper to recurse for Size
int Recurse_Size(const Node* subroot) const;

// Private helper to recursively copy tree
Node* Recurse_Copy(const Node* nd);

// Private helper to recursively free memory
void Recurse_Clear(Node*& nd);

// Render helper
void renderHelper(Node* node, PNG& img) const;

// Rotate helper
void Recurse_Rotate(Node *nd, int rootWidth, int rootHeight);
