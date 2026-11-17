#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include "texprintf.h"
#include "testfonts.h"
#include "config.h"
#ifdef __MINGW32__
#include <windows.h>
#endif

#ifdef UTFTEX_WINDOWS_CLI
#include "windows_cli.h"
int wmain(int argc, wchar_t **wargv)
#else
int main(int argc, char **argv)
#endif
{
#ifdef UTFTEX_WINDOWS_CLI
	char **argv = WindowsUtf8Args(argc, wargv);
#endif
	int i, c, e=1;
	int printsource=0;
	int boxtree=0;
	int test_stexprintf=0;
	int done=0;
	int ret=0;
	int combine_errors=0;
	char *symbols=NULL;
#ifdef __MINGW32__
	UINT oldcp = GetConsoleOutputCP();
	SetConsoleOutputCP(CP_UTF8);
#endif
	/* MinGW's getopt diagnostics can crash in warnx with the wide entry point. */
	opterr=0;
	while (e)
	{
		static struct option long_options[] =
		{
			{"line-width",  required_argument, 0, 'l'},
			{"symbol-list",       no_argument, 0, 's'},
			{"test-texsymbols",   no_argument, 0, 'T'},
			{"version",           no_argument, 0, 'v'},
			{"help",              no_argument, 0, 'h'},
			{"show-input",        no_argument, 0, 'i'},
			{"wchar-width", required_argument, 0, 'w'},
			{"fchar-width", required_argument, 0, 'f'},
			{"default-font",required_argument, 0, 'F'},
			{"box-tree",          no_argument, 0, 'B'},
			{"test-fonts",  required_argument, 0, 't'},
			{"test-stexprintf",  required_argument, 0, 'S'},
			{"ascii",             no_argument, 0, 'A'},
			{"combine-errors",    no_argument, 0, 'E'},
			{"mapsupersub",       no_argument, 0, 'm'},
			{"avoidcombining" ,   no_argument, 0, 'a'},
			{"end-options"    ,   no_argument, 0, 'e'},
			{0, 0, 0, 0}
		};
		int option_index = 0;
		c = getopt_long (argc, argv, "hl:sTviw:f:F:BtSAEmae",long_options, &option_index);
		if (c == -1)
			break;

		switch (c)
		{
			case 'h':
				puts("Usage: utftex [options] [equation] ...\n"
				     "Render LaTeX equations as UTF-8 text; read stdin if no equation is given.\n"
				     "  -h, --help                 Show this help and exit\n"
				     "  -v, --version              Show version\n"
				     "  -l, --line-width N         Set output line width (0: unlimited)\n"
				     "  -w, --wchar-width N        Set wide character width\n"
				     "  -f, --fchar-width N        Set full width character width\n"
				     "  -F, --default-font NAME    Set default font\n"
				     "  -i, --show-input           Show source equations\n"
				     "  -A, --ascii                Use ASCII drawing characters\n"
				     "  -E, --combine-errors       Combine error messages\n"
				     "  -m, --mapsupersub          Toggle sub/superscript mapping\n"
				     "  -a, --avoidcombining       Toggle combining characters\n"
				     "  -s, --symbol-list          List supported symbols\n"
				     "  -T, --test-texsymbols      List symbols in machine readable format\n"
				     "  -t, --test-fonts ARG       Print font tables\n"
				     "  -S, --test-stexprintf ARG  Use string rendering\n"
				     "  -B, --box-tree             Print box structure\n"
				     "  -e, --end-options, --      End option parsing");
				goto cleanup;
			case 'l':
				if (!optarg)
				{
					fprintf(stderr, "Error: --line-width requires an integer as argument\n");
					return 1;
				}

				TEXPRINTF_LW=atoi(optarg);
				break;
			case 's':
				texlistsymbols();
				done++;
				break;
			case 'T':
				symbols = texsymbols_str();
				puts(symbols);
				texfree(symbols);
				done++;
				break;
			case 't':
				TestFonts();
				done++;
				break;
			case 'v':
				printf("   __  ____________________    _  __\n");
				printf("  / / / /_  __/ ____/_  __/__ | |/ /\n");
				printf(" / / / / / / / /_    / / / _ \\|   / \n");
				printf("/ /_/ / / / / __/   / / /  __/   |  \n");
				printf("\\____/ /_/ /_/     /_/  \\___/_/|_|  \n");
				printf("This is utftex version %s\nPowered by %s\n", UTFTEXVERSION, PACKAGE_STRING);
				done++;
				break;
			case 'i':
				printsource=1;
				break;
			case 'w':
				if (!optarg)
				{
					fprintf(stderr, "Error: --wchar-width requires the number of spaces for a wide character (1 or 2)\n");
					return 1;
				}

				TEXPRINTF_WCW=atoi(optarg);
				break;
			case 'f':
				if (!optarg)
				{
					fprintf(stderr, "Error: --fchar-width requires the number of spaces for a full width character (1 or 2)\n");
					return 1;
				}

				TEXPRINTF_FCW=atoi(optarg);
				break;
			case 'F':
				if (!optarg)
				{
					fprintf(stderr, "Error: --default-font requires the default font style name\n");
					return 1;
				}
				SetRootFont(optarg);
				break;
			case 'B':
				boxtree=1;
				break;
			case 'S':
				test_stexprintf=1;
				break;
			case 'A':
				SetStyleASCII();
				break;
			case 'E':
				combine_errors = 1;
				break;
			case 'm':
				ToggleMapSuperSub();
				break;
			case 'a':
				ToggleAvoidCombining();
				break;
			case 'e':
				e=0;
				break;
			case '?':
			default:
				fprintf(stderr, "Error: unknown option or missing argument; use --help for usage\n");
				ret=1;
				goto cleanup;
		}
	}

	if (optind < argc)
	{
		while (optind < argc)
		{
			if (printsource)
				printf("%s\n",argv[optind]);
			if (test_stexprintf) {
				char *str = stexprintf("%s\n",argv[optind]);
				puts(str);
				texfree(str);
			}
			else
				texprintf("%s\n",argv[optind]);
				
			if (combine_errors) {
				char *err = texerrors_str();
				fprintf(stderr, "ERRORS: %s\n", err);
				texfree(err);
			}
			else
				texerrors();
			if (boxtree)
				texboxtree("%s\n",argv[optind]);
			ret|=TEXPRINTF_ERR;
			done++;
			optind++;
		}
	}

	if (!done)
	{
		char *buffer;
		int Na=50;
		char ch;
		buffer=malloc(Na*sizeof(char));
		i=0;
		while(read(STDIN_FILENO, &ch, 1) > 0)
		{
			buffer[i++]=ch;
			if (i==Na)
			{
				Na+=50;
				buffer=realloc(buffer, Na*sizeof(char));
			}
		}
		buffer[i]='\0';
		if (printsource)
			printf("%s\n",buffer);
			
		if (test_stexprintf) {
			char *str = stexprintf("%s\n",buffer);
			puts(str);
			texfree(str);
		}
		else
			texprintf("%s\n",buffer);
			
		if (combine_errors) {
			char *err = texerrors_str();
			fprintf(stderr, "ERRORS: %s\n", err);
			texfree(err);
		}
		else
			texerrors();
		if (boxtree)
			texboxtree("%s\n",argv[optind]);
		ret|=TEXPRINTF_ERR;
	}

cleanup:
#ifdef __MINGW32__
	SetConsoleOutputCP(oldcp);
#endif
#ifdef UTFTEX_WINDOWS_CLI
	WindowsFreeArgs(argc, argv);
#endif
	return ret;
}
