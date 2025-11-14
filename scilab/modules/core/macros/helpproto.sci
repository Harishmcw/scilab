function str = helpproto(page)
    arguments
        page (1, 1) {mustBeA(page, "string")}
    end

    path = get_absolute_file_path();
    path = fullfile(path, "..", "etc", "help_proto.xsl");

    str = %_help(page, path);
end
