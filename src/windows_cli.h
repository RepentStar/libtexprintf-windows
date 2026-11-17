#ifndef WINDOWS_CLI_H
#define WINDOWS_CLI_H

#include <fcntl.h>
#include <io.h>
#include <windows.h>

/* Keep the command line and redirected streams in UTF-8, with LF newlines. */
static char **WindowsUtf8Args(int argc, wchar_t **wargv)
{
	int i;
	char **argv = calloc(argc + 1, sizeof(*argv));
	if (!argv)
		exit(1);
	for (i=0; i<argc; i++)
	{
		int n = WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, NULL, 0, NULL, NULL);
		argv[i] = malloc(n);
		if (!argv[i] || !WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, argv[i], n, NULL, NULL))
			exit(1);
	}
	_setmode(_fileno(stdin), _O_BINARY);
	_setmode(_fileno(stdout), _O_BINARY);
	_setmode(_fileno(stderr), _O_BINARY);
	return argv;
}

static void WindowsFreeArgs(int argc, char **argv)
{
	int i;
	for (i=0; i<argc; i++)
		free(argv[i]);
	free(argv);
}

#endif
