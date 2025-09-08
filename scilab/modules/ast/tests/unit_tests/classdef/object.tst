// classdef_object_smoke_tests.sce
// General test cases exercising classdef & objects
// Run with: exec('classdef_object_smoke_tests.sce', -1)

// --------------- Helpers ---------------
function expect_ok(exprstr)
    err = execstr(exprstr, 'errcatch');
    if err <> 0 then
        error(msprintf("Unexpected error for: %s", exprstr));
    end
endfunction

function expect_err(exprstr)
    err = execstr(exprstr, 'errcatch');
    if err == 0 then
        error(msprintf("Expected error not thrown for: %s", exprstr));
    end
endfunction

function assert_equal_num(a, b, ctx)
    if a <> b then
        error(msprintf("assert_equal failed (%s): %s <> %s", ctx, string(a), string(b)));
    end
endfunction

function assert_equal_str(a, b, ctx)
    if a <> b then
        error(msprintf("assert_equal failed (%s): ''%s'' <> ''%s''", ctx, string(a), string(b)));
    end
endfunction

function assert_equal_vec(a, b, ctx)
    if size(a, "*") <> size(b, "*") then
        error(msprintf("assert_equal failed (%s): size mismatch", ctx));
    end
    if or(a <> b) then
        error(msprintf("assert_equal failed (%s): values differ", ctx));
    end
endfunction

mprintf("=== classdef/object smoke tests ===\n");
/*
// -------------------------------------------------------------
// Basic class, ctor args, simple method
// -------------------------------------------------------------
classdef T1_Point
    properties
        x = 0
        y = 0
    end

    methods
        function T1_Point(xx, yy)
            if argn(2) >= 2 then
                this.x = xx;
                this.y = yy;
            end
        end

        function r = norm()
            r = sqrt(this.x ^ 2 + this.y ^ 2);
        end
    end
end

p = T1_Point(3,4);
assert_equal_num(p.norm(), 5, "T1_Point.norm");


// -------------------------------------------------------------
// Inheritance & override, multiple returns
// -------------------------------------------------------------
classdef T2_Shape
    methods
        function a = area(this)
            a = 0;
        end
    end
end

classdef T2_Rectangle < T2_Shape
    properties
        w = 3
        h = 4
    end

    methods
        function T2_Rectangle(ww, hh)
            if argn(2) >= 2 then
                this.w = ww;
                this.h = hh;
            end
        end

        function a = area()
            a = this.w * this.h;
        end

        function [mn, mx] = sides()
            if this.w < this.h then
                mn = this.w;
                mx = this.h;
            else
                mn = this.h;
                mx = this.w;
            end
        end
    end
end

r = T2_Rectangle();
assert_equal_num(r.area(), 12, "T2_Rectangle.area default");
r2 = T2_Rectangle(5, 6);
assert_equal_num(r2.area(), 30, "T2_Rectangle.area custom");
[mn, mx] = r2.sides();
assert_equal_vec([mn mx], [5 6], "T2_Rectangle.sides");

// -------------------------------------------------------------
// Multiple inheritance, deterministic MRO for conflicts
// -------------------------------------------------------------
classdef T3_A
    methods
        function s = who()
            s = "A";
        end
    end
end

classdef T3_B
    methods
        function s = who()
            s = "B";
        end
    end
end

classdef T3_C < T3_A & T3_B
end

classdef T3_D < T3_B & T3_A
end

assert_equal_str(T3_C().who(), "A", "T3_C who() should prefer first base");
assert_equal_str(T3_D().who(), "B", "T3_D who() should prefer first base");

// -------------------------------------------------------------
// Shadowing: derived property hides base property in base method
// -------------------------------------------------------------
classdef T4_Base
    properties
        p = 10
    end

    methods
        function v = getP()
            v = this.p
        end
    end
end

classdef T4_Derived < T4_Base
    properties
        p = 1
    end
end

assert_equal_num(T4_Derived().getP(), 10, "not shadowing of property in base method");
assert_equal_num(T4_Derived().p, 1, "shadowing of property in base method");

*/
// -------------------------------------------------------------
// Methods with multiple outputs and regular parameters
// -------------------------------------------------------------
classdef T5_Calc
    methods
        function [q, r] = divmod(a, b)
            q = floor(a / b);
            r = a - q * b;
        end
    end
end

[q, r] = T5_Calc().divmod(17, 5);
assert_equal_vec([q r], [3 2], "T5_Calc.divmod");

/*
// -------------------------------------------------------------
// T7) Ctor with args + method consuming external args
// -------------------------------------------------------------
classdef T7_Line
  properties
    a = 1
    b = 0
  end
  methods
    function T7_Line(aa, bb)
      if argn(2) >= 2 then this.a = aa; this.b = bb; end
    end
    function y = eval(this, x)
      y = this.a * x + this.b;
    end
  end
end

ln = T7_Line(2, 10);
assert_equal_num(ln.eval(7), 24, "T7_Line.eval");

// -------------------------------------------------------------
// T8) Default methods injected (disp/outline) exist and return strings
// -------------------------------------------------------------
classdef T8_Plain
  properties, x = 123, end
end

// outline should exist by default (unless you already override it)
s = T8_Plain().outline();
if type(s) <> 10 then // not a string
  error("T8_Plain.outline() should return a string");
end
*/
mprintf("=== All smoke tests passed ✅ ===\n");
