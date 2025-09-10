/**
 * @file            threetree.cpp
 * @author          your CWL
 * @description     Implementation of ThreeTree functions
 *
 * THIS FILE WILL BE SUBMITTED
 **/

 #include "threetree.h"

 /**
  * ThreeTree constructor given tolerance for variance.
  **/
 ThreeTree::ThreeTree(PNG &imIn, double tol)
 {
     /* Complete your implementation below */
 
     Stats s = Stats(imIn);
     root = BuildTree(s, {0, 0}, imIn.width(), imIn.height(), tol);
 }
 
 /**
  * Helper for the ThreeTree constructor.
  **/
 Node *ThreeTree::BuildTree(Stats &s, pair<int, int> ul, int w, int h, double tol)
 {
 
     Node *ret_node = new Node(s, ul, w, h);
 
     if (h <= 1 && w <= 1)
     {
         ret_node->A = NULL;
         ret_node->B = NULL;
         ret_node->C = NULL;
     }
     else if (tol != 0.0 && ret_node->var <= tol)
     {
         ret_node->A = NULL;
         ret_node->B = NULL;
         ret_node->C = NULL;
     }
     else
     {
 
         if (h > w)
         {
             if (h == 2)
             {
                 // MAKE B NULL, SET A AND C TO ONE PIXEL EACH
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w, 1, tol);
                 ret_node->B = NULL;
                 ret_node->C = BuildTree(s, {ul.first, ul.second + 1}, w, 1, tol);
             }
             else if (h % 3 == 2)
             {
                 // GIVE A AND C ONE EXTRA PIXEL EACH
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w, h / 3 + 1, tol);
                 ret_node->B = BuildTree(s, {ul.first, ul.second + (h / 3) + 1}, w, h / 3, tol);
                 ret_node->C = BuildTree(s, {ul.first, ul.second + 2 * (h / 3) + 1}, w, h / 3 + 1, tol);
             }
             else if (h % 3 == 1)
             {
                 // GIVE B EXTRA PIXEL
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w, h / 3, tol);
                 ret_node->B = BuildTree(s, {ul.first, ul.second + (h / 3)}, w, h / 3 + 1, tol);
                 ret_node->C = BuildTree(s, {ul.first, ul.second + 2 * (h / 3) + 1}, w, h / 3, tol);
             }
             else
             {
                 // SPLIT EQUALLY
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w, h / 3, tol);
                 ret_node->B = BuildTree(s, {ul.first, ul.second + (h / 3)}, w, h / 3, tol);
                 ret_node->C = BuildTree(s, {ul.first, ul.second + 2 * (h / 3)}, w, h / 3, tol);
             }
         }
         else
         {
             if (w == 2)
             {
                 // SET B TO NULL, GIVE A AND C 1 PIXEL WIDTH EACH
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, 1, h, tol);
                 ret_node->B = NULL;
                 ret_node->C = BuildTree(s, {ul.first + 1, ul.second}, 1, h, tol);
             }
             else if (w % 3 == 2)
             {
                 // GIVE A AND C EXTRA PIXEL EACH
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w / 3 + 1, h, tol);
                 ret_node->B = BuildTree(s, {ul.first + (w / 3) + 1, ul.second}, w / 3, h, tol);
                 ret_node->C = BuildTree(s, {ul.first + 2 * (w / 3) + 1, ul.second}, w / 3 + 1, h, tol);
             }
             else if (w % 3 == 1)
             {
                 // GIVE B EXTRA PIXEL
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w / 3, h, tol);
                 ret_node->B = BuildTree(s, {ul.first + (w / 3), ul.second}, w / 3 + 1, h, tol);
                 ret_node->C = BuildTree(s, {ul.first + 2 * (w / 3) + 1, ul.second}, w / 3, h, tol);
             }
             else
             {
                 // SPLIT EQUALLY
                 ret_node->A = BuildTree(s, {ul.first, ul.second}, w / 3, h, tol);
                 ret_node->B = BuildTree(s, {ul.first + (w / 3), ul.second}, w / 3, h, tol);
                 ret_node->C = BuildTree(s, {ul.first + 2 * (w / 3), ul.second}, w / 3, h, tol);
             }
         }
     }
 
     return ret_node;
 }
 
 /**
  * Render ThreeTree and return the resulting image.
  **/
 PNG ThreeTree::Render() const
 {
     // Create a PNG image with the same dimensions as the original
     PNG outputImage(root->width, root->height);
 
     // Helper function to draw rectangles
     renderHelper(root, outputImage);
 
     return outputImage;
 }
 
 /**
  * Delete allocated memory.
  **/
 void ThreeTree::Clear()
 {
 
     Recurse_Clear(root);
 }
 
 /**
  * Copy other tree into this tree object.
  **/
 void ThreeTree::Copy(const ThreeTree &other)
 {
 
     root = Recurse_Copy(other.root);
 }
 
 /**
  * Returns the number of nodes in the tree
  **/
 int ThreeTree::Size() const
 {
     return Recurse_Size(root);
 }
 
 /**
  * Returns the number of leaf nodes in the tree
  **/
 int ThreeTree::NumLeaves() const
 {
 
     return Recurse_NumLeaves(root);
 }
 
 /**
  * Rearranges the tree contents so that when rendered, the image appears
  * to be rotated 90 degrees clockwise.
  * See threetree.h for specification details.
  *
  * You may want a recursive helper function for this.
  **/
 void ThreeTree::RotateCW()
 {
     if (root)
     {
         Recurse_Rotate(root, root->width, root->height);
     }
 }
 
 /*****************************************************************
  * IF YOU HAVE DEFINED ANY PRIVATE FUNCTIONS IN sqtree-private.h, *
  * ADD YOUR IMPLEMENTATIONS BELOW                                 *
  *****************************************************************/
 
 /**
  * Recursively returns number of leaf nodes in the tree
  **/
 int ThreeTree::Recurse_NumLeaves(const Node *subroot) const
 {
 
     if (subroot == NULL)
     {
         return 0;
     }
     else if (subroot->A == NULL && subroot->B == NULL && subroot->C == NULL)
     {
         return 1;
     }
     else
     {
         return Recurse_NumLeaves(subroot->A) + Recurse_NumLeaves(subroot->B) + Recurse_NumLeaves(subroot->C);
     }
 }
 
 /**
  * Recursively returns number of nodes in the tree
  **/
 int ThreeTree::Recurse_Size(const Node *subroot) const
 {
 
     if (subroot == NULL)
     {
         return 0;
     }
     else
     {
         return 1 + Recurse_Size(subroot->A) + Recurse_Size(subroot->B) + Recurse_Size(subroot->C);
     }
 }
 
 // Private helper to recursively copy tree
 Node *ThreeTree::Recurse_Copy(const Node *nd)
 {
 
     if (nd == NULL)
     {
         return NULL;
     }
     else
     {
         Node *ret_node = new Node(nd->upleft, nd->width, nd->height, nd->avg, nd->var);
         ret_node->A = Recurse_Copy(nd->A);
         ret_node->B = Recurse_Copy(nd->B);
         ret_node->C = Recurse_Copy(nd->C);
 
         return ret_node;
     }
 }
 
 // Private helper to recursively free memory
 void ThreeTree::Recurse_Clear(Node *&nd)
 {
 
     if (nd == NULL)
     {
         return;
     }
     else
     {
         Recurse_Clear(nd->A);
         Recurse_Clear(nd->B);
         Recurse_Clear(nd->C);
         delete nd;
         nd = NULL;
     }
 }
 
 // Renderhelper
 void ThreeTree::renderHelper(Node *node, PNG &img) const
 {
     if (node == nullptr)
     {
         return;
     }
 
     // If this node is a leaf, draw the rectangle on the image
     if (node->A == nullptr && node->B == nullptr && node->C == nullptr)
     {
         int x = node->upleft.first;
         int y = node->upleft.second;
         int w = node->width;
         int h = node->height;
 
         // Draw the rectangle with the average color
         for (int i = x; i < x + w; i++)
         {
             for (int j = y; j < y + h; j++)
             {
                 RGBAPixel *pixel = img.getPixel(i, j);
                 pixel->r = node->avg.r;
                 pixel->g = node->avg.g;
                 pixel->b = node->avg.b;
             }
         }
     }
 
     // Recursively call renderHelper for the three subtrees (A, B, and C)
     renderHelper(node->A, img);
     renderHelper(node->B, img);
     renderHelper(node->C, img);
 }
 
 // Rotate helper
 void ThreeTree::Recurse_Rotate(Node *nd, int rootWidth, int rootHeight) {
     if (!nd) {
         return;
     }
 
     int newX = rootHeight - (nd->upleft.second + nd->height);
     int newY = nd->upleft.first;
     nd->upleft = {newX, newY};
 
 
     bool shouldSwap = false;
     
     if (nd->height > nd->width) {
         shouldSwap = true;
     }
     else if (nd->width == nd->height) {
         if (nd->A && nd->C) {
             if (nd->A->upleft.second < nd->C->upleft.second) {
                 shouldSwap = true;
             }
         }
     }
 
 
     if (shouldSwap) {
         swap(nd->A, nd->C);
     }
 
     swap(nd->width, nd->height);
     Recurse_Rotate(nd->A, rootWidth, rootHeight);
     Recurse_Rotate(nd->B, rootWidth, rootHeight);
     Recurse_Rotate(nd->C, rootWidth, rootHeight);
 }
 