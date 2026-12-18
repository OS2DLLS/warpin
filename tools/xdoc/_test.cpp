/*
 *@@ ParseFunction:
 *      this gets called from ParseDeclComment with
 *      a declaration block to check whether this
 *      is a function.
 *
 *      If so, we return a newly created XDFunction
 *      instance.
 *
 *      If not, we return NULL.
 */

XDFunction* XDSourceFile::ParseFunction(XDClass *pOwningClass,    // in: class of which this is a member
                                                                  // or NULL
                                        string &strComment,       // in: current comment block
                                        string &strDeclBlock)     // in: decl header block up to opening bracket;
                                                                  // truly dangerous
                          const
    : whatever(blah)
{
}


