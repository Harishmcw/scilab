classdef test
    properties
        value = 0
    end

    methods
        function enum(val)
            arguments
                val = 0;
            end

            this.value = val;
        end
    end
end

test();
