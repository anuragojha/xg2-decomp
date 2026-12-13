import difflib,sys
from pycparser import c_parser,c_generator
p=c_parser.CParser(); g=c_generator.CGenerator()
a=sys.argv[1]
x=g.visit(p.parse(open(f"perm/{a}/base.c").read())).splitlines()
y=g.visit(p.parse(open(sys.argv[2]).read())).splitlines()
print("\n".join(difflib.unified_diff(x,y,lineterm="",n=1)))
