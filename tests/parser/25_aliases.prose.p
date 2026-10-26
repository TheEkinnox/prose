Program
|  AliasDeclaration
|  |  Start: (1:1) KW_ALIAS(alias)
|  |  Name: 'Index'
|  |  Type:
|  |  |  Base: uptr
|  |  |  Modifiers: None
|  AliasDeclaration
|  |  Start: (2:1) KW_ALIAS(alias)
|  |  Name: 'BytePointer'
|  |  Type:
|  |  |  Base: byte
|  |  |  Modifiers:
|  |  |  |  Pointer
|  |  |  |  |  Start: (2:25) OP_STAR(*)
|  AliasDeclaration
|  |  Start: (3:1) KW_ALIAS(alias)
|  |  Name: 'ByteArray'
|  |  Type:
|  |  |  Base: byte
|  |  |  Modifiers:
|  |  |  |  DynamicArray
|  |  |  |  |  Start: (3:23) LBRACKET([)
|  AliasDeclaration
|  |  Start: (4:1) KW_ALIAS(alias)
|  |  Name: 'Matrix'
|  |  Type:
|  |  |  Base: i32
|  |  |  Modifiers:
|  |  |  |  FixedArray
|  |  |  |  |  Start: (4:19) LBRACKET([)
|  |  |  |  |  (4:20) LIT_INTEGER(4)
|  |  |  |  |  |  Postfix: None
|  |  |  |  FixedArray
|  |  |  |  |  Start: (4:22) LBRACKET([)
|  |  |  |  |  (4:23) LIT_INTEGER(4)
|  |  |  |  |  |  Postfix: None
|  AliasDeclaration
|  |  Start: (5:1) KW_ALIAS(alias)
|  |  Name: 'View'
|  |  Type:
|  |  |  Base: byte
|  |  |  Modifiers:
|  |  |  |  Slice
|  |  |  |  |  Start: (5:18) LBRACKET([)
|  AliasDeclaration
|  |  Start: (6:1) KW_ALIAS(alias)
|  |  Name: 'ObjectPointer'
|  |  Type:
|  |  |  Base: MyType
|  |  |  Modifiers:
|  |  |  |  Pointer
|  |  |  |  |  Start: (6:29) OP_STAR(*)