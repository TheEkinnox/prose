Program
|  VariableDeclaration
|  |  Start: (1:1) IDENTIFIER(a)
|  |  IsConst: false
|  |  Name: 'a'
|  |  Type:
|  |  |  Base: i32
|  |  |  Modifiers: None
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (2:1) IDENTIFIER(b)
|  |  IsConst: false
|  |  Name: 'b'
|  |  Type:
|  |  |  Base: MyType
|  |  |  Modifiers: None
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (4:1) IDENTIFIER(ptr)
|  |  IsConst: false
|  |  Name: 'ptr'
|  |  Type:
|  |  |  Base: i32
|  |  |  Modifiers:
|  |  |  |  Pointer
|  |  |  |  |  Start: (4:10) OP_STAR(*)
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (5:1) IDENTIFIER(ref)
|  |  IsConst: false
|  |  Name: 'ref'
|  |  Type:
|  |  |  Base: i32
|  |  |  Modifiers:
|  |  |  |  Reference
|  |  |  |  |  Start: (5:10) OP_BITWISE_AND(&)
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (7:1) IDENTIFIER(dynamic)
|  |  IsConst: false
|  |  Name: 'dynamic'
|  |  Type:
|  |  |  Base: byte
|  |  |  Modifiers:
|  |  |  |  DynamicArray
|  |  |  |  |  Start: (7:15) LBRACKET([)
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (8:1) IDENTIFIER(fixed)
|  |  IsConst: false
|  |  Name: 'fixed'
|  |  Type:
|  |  |  Base: byte
|  |  |  Modifiers:
|  |  |  |  FixedArray
|  |  |  |  |  Start: (8:13) LBRACKET([)
|  |  |  |  |  (8:14) LIT_INTEGER(16)
|  |  |  |  |  |  Postfix: None
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (9:1) IDENTIFIER(slice)
|  |  IsConst: false
|  |  Name: 'slice'
|  |  Type:
|  |  |  Base: byte
|  |  |  Modifiers:
|  |  |  |  Slice
|  |  |  |  |  Start: (9:13) LBRACKET([)
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (11:1) IDENTIFIER(complex)
|  |  IsConst: false
|  |  Name: 'complex'
|  |  Type:
|  |  |  Base: u8
|  |  |  Modifiers:
|  |  |  |  DynamicArray
|  |  |  |  |  Start: (11:13) LBRACKET([)
|  |  |  |  Pointer
|  |  |  |  |  Start: (11:15) OP_STAR(*)
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (12:1) IDENTIFIER(other)
|  |  IsConst: false
|  |  Name: 'other'
|  |  Type:
|  |  |  Base: MyType
|  |  |  Modifiers:
|  |  |  |  Pointer
|  |  |  |  |  Start: (12:15) OP_STAR(*)
|  |  |  |  FixedArray
|  |  |  |  |  Start: (12:16) LBRACKET([)
|  |  |  |  |  (12:17) LIT_INTEGER(4)
|  |  |  |  |  |  Postfix: None
|  |  Initializer: None
|  VariableDeclaration
|  |  Start: (13:1) IDENTIFIER(view)
|  |  IsConst: false
|  |  Name: 'view'
|  |  Type:
|  |  |  Base: MyType
|  |  |  Modifiers:
|  |  |  |  Reference
|  |  |  |  |  Start: (13:14) OP_BITWISE_AND(&)
|  |  |  |  Slice
|  |  |  |  |  Start: (13:15) LBRACKET([)
|  |  Initializer: None