#include <string.h>
#include <iostream>
#include "treeNodes.h"
#include "treeUtils.h"
#include "symbolTable.h"
#include "semantics.h"
#include "parser.tab.h"

static int goffset = 0;
static int foffset = 0;
static int toffset = 0;
static int newScope = 1;

TreeNode *semanticAnalysis(TreeNode *syntree, 
                           SymbolTable *symtabX, 
                           int &globalOffset)
{
   syntree = loadIOLib(syntree);
   treeTraverse(syntree, symtabX);
   return syntree;
}

void treeTraverse(TreeNode *tree, SymbolTable *symtab)
{
   //printf("=======%s========\n", tree->attr.name);
   TreeNode *temp;
   if(tree == NULL) return;
   //printf("=======%s========\n", tree->attr.name);
   if(tree->nodekind != StmtK || tree->kind.stmt != CompoundK)
   {
      newScope = 1;
   }
   if(tree->nodekind == DeclK)
   {
      switch(tree->kind.decl)
      {
         case VarK:
            treeTraverse(tree->child[0], symtab); //no break on purpose
         case ParamK:
            symtab->insert(tree->attr.name, tree);
            if(symtab->depth() == 1)
            {
               tree->varKind = Global;
               tree->offset = goffset;
               goffset -= tree->size;
            }
            else if(tree->isStatic) 
            {
               tree->varKind = LocalStatic;
               tree->offset = goffset;
               goffset -= tree->size;
               //symtab->insetGlobal();
            }
            else
            {
               tree->varKind = Local;
               tree->offset = foffset;
               foffset -= tree->size;
            }
            if(tree->kind.decl == ParamK){
               tree->varKind = Parameter;
            }
            else if(tree->isArray) {tree->offset--;} // pt to array after size
            break;
         case FuncK:
            newScope = 0;
            foffset = -2;
            tree->varKind = Global;
            symtab->insert(tree->attr.name, tree);
            symtab->enter(tree->attr.name);
            treeTraverse(tree->child[0], symtab);
            tree->size = foffset;
            treeTraverse(tree->child[1], symtab);
            symtab->leave();
            foffset = -2;
            //treeTraverse(tree->sibling, symtab);
            newScope = 1;
            break;
        /* case ParamK:

            symtab->insert(tree->attr.name, tree);
            if(symtab->depth() == 1)
            {
               tree->varKind = Parameter;
               tree->offset = goffset;
               goffset -= tree->size;
            }
            else if(tree->isStatic)
            {
               tree->varKind = Parameter;
               tree->offset = goffset;
               goffset -= tree->size;
            }
            else
            {
               tree->varKind = Parameter;
               tree->offset = foffset;
               foffset -= tree->size;
            }
            break;*/
      }
   }
   else if(tree->nodekind == StmtK)
   {
      switch(tree->kind.stmt)
      {
         case CompoundK:
            toffset = foffset;
            if(newScope == 1) {symtab->enter((char *)"compoundStmt");}
            treeTraverse(tree->child[0], symtab); //process declarations
            tree->size = foffset;
            treeTraverse(tree->child[1], symtab);
            foffset = toffset;
            if(newScope ==1) {symtab->leave();} //end of processing of the compound statement
            newScope = 1;                 //because you can throw away the scope.
            break;
         //case IfK:
            //break;
         //case WhileK:
            //break;
         case ForK:
            symtab->enter((char *)"ForStmt");
            toffset = foffset;
            treeTraverse(tree->child[0], symtab);
            foffset -= 2;
            tree->size = foffset;
            treeTraverse(tree->child[1], symtab);
            treeTraverse(tree->child[2], symtab);
            foffset = toffset;
            symtab->leave();
            break;
         default:
            treeTraverse(tree->child[0], symtab);
            treeTraverse(tree->child[1], symtab);
            treeTraverse(tree->child[2], symtab);
            break;
      }
   }
   else if(tree->nodekind == ExpK)
   {
      switch(tree->kind.exp)
      {
         case AssignK:
            treeTraverse(tree->child[0], symtab);
            tree->type = tree->child[0]->type;
            //tree->isArray = tree->child[0]->isArray;
            treeTraverse(tree->child[1], symtab);
            treeTraverse(tree->child[2], symtab);
            break;
         case CallK:
            treeTraverse(tree->child[0], symtab);
            if(temp = (TreeNode *)(symtab->lookup(tree->attr.name)))
            {
               tree->type = temp->type;
               tree->offset = temp->offset;
            }
            break;
         case ConstantK:
            if(tree->type == Char && tree->isArray)
            {
               tree->varKind = Global;
               tree->offset = goffset - 1;
               goffset -= tree->size;
            }
            break;
         case IdK:
            if((temp = (TreeNode *)(symtab->lookup(tree->attr.name))))
            {
               tree->type = temp->type;
               tree->isStatic = temp->isStatic;
               tree->isArray = temp->isArray;
               tree->size = temp->size;
               tree->varKind = temp->varKind;
               tree->offset = temp->offset;
            }
            else{
               printf("Not found: %s\n", tree->attr.name);
            }
            break;
         case OpK:
            treeTraverse(tree->child[0], symtab);
            if(tree->attr.op == AND || tree->attr.op == OR || tree->attr.op == EQ || tree->attr.op == NEQ || tree->attr.op ==  LEQ || tree->attr.op == '<' || tree->attr.op == GEQ || tree->attr.op == '>' || tree->attr.op == NOT){
               tree->type = Boolean;
            }
            else if(tree->attr.op == '=' || tree->attr.op == '['){
               tree->type = tree->child[0]->type;
            }
            else{
               tree->type = Integer;
            }
            treeTraverse(tree->child[1], symtab);
            treeTraverse(tree->child[2], symtab);
            break;
      }
   }
   treeTraverse(tree->sibling, symtab);
}

TreeNode *loadIOLib(TreeNode *tree)
{
   TreeNode *input, *output, *param_output;
   TreeNode *inputb, *outputb, *param_outputb;
   TreeNode *inputc, *outputc, *param_outputc;
   TreeNode *outnl;

   input = newDeclNode(FuncK, Integer);
      input->lineno = -1;
      input->attr.name = strdup("input");
      input->type = Integer;
   inputb = newDeclNode(FuncK, Boolean);;
      inputb->lineno = -1;
      inputb->attr.name = strdup("inputb");
      inputb->type = Boolean;
   inputc = newDeclNode(FuncK, Boolean);;
      inputc->lineno = -1;
      inputc->attr.name = strdup("inputc");
      inputc->type = Char;
   param_output = newDeclNode(ParamK, Void);;
      param_output->lineno = -1;
      param_output->attr.name = strdup("*dummy*");
      param_output->type = Integer;
   output = newDeclNode(FuncK, Void);;
      output->lineno = -1;
      output->attr.name = strdup("output");
      output->type = Void;
      output->child[0] = param_output;
   param_outputb = newDeclNode(ParamK, Void);;
      param_outputb->lineno = -1;
      param_outputb->attr.name = strdup("*dummy*");
      param_outputb->type = Boolean;
   outputb = newDeclNode(FuncK, Void);;
      outputb->lineno = -1;
      outputb->attr.name = strdup("outputb");
      outputb->type = Void;
      outputb->child[0] = param_outputb;
   param_outputc = newDeclNode(ParamK, Void);;
      param_outputc->lineno = -1;
      param_outputc->attr.name = strdup("*dummy*");
      param_outputc->type = Char;
   outputc = newDeclNode(FuncK,Void);;
      outputc->lineno = -1;
      outputc->attr.name = strdup("outputc");
      outputc->type = Void;
      outputc->child[0] = param_outputc;
   outnl = newDeclNode(FuncK, Void);;
      outnl->lineno = -1;
      outnl->attr.name = strdup("outnl");
      outnl->type = Void;

   //link them and prefix the tree we are interested in traversing
   //This will put the symbols in the symbol table.
   input->sibling = output;
   output->sibling = inputb;
   inputb->sibling = outputb;
   outputb->sibling = inputc;
   inputc->sibling = outputc;
   outputc->sibling = outnl;
   outnl->sibling = tree; //add in the tree we were given
   return input;
}
