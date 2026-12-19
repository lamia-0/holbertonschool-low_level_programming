
#include <elf.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * fail - Prints an error and exits
 * @message: Error message
 * @filename: Filename associated with the error
 */
static void fail(const char *message, const char *filename)
{
	dprintf(STDERR_FILENO, "Error: %s %s\n", message, filename);
	exit(98);
}

/**
 * print_osabi - Prints the operating system ABI
 * @abi: OS/ABI identifier
 */
static void print_osabi(unsigned char abi)
{
	const char *name = NULL;

	if (abi == ELFOSABI_SYSV)
		name = "UNIX - System V";
	else if (abi == ELFOSABI_HPUX)
		name = "UNIX - HP-UX";
	else if (abi == ELFOSABI_NETBSD)
		name = "UNIX - NetBSD";
	else if (abi == ELFOSABI_GNU)
		name = "UNIX - GNU";
	else if (abi == ELFOSABI_SOLARIS)
		name = "UNIX - Solaris";
	else if (abi == ELFOSABI_AIX)
		name = "UNIX - AIX";
	else if (abi == ELFOSABI_IRIX)
		name = "UNIX - IRIX";
	else if (abi == ELFOSABI_FREEBSD)
		name = "UNIX - FreeBSD";
	else if (abi == ELFOSABI_TRU64)
		name = "UNIX - TRU64";
	else if (abi == ELFOSABI_ARM)
		name = "ARM";
	else if (abi == ELFOSABI_STANDALONE)
		name = "Standalone App";
	if (name != NULL)
		printf("  %-34s %s\n", "OS/ABI:", name);
	else
		printf("  %-34s <unknown: %x>\n", "OS/ABI:", abi);
}

/**
 * print_ident - Prints ELF identification fields
 * @data: ELF header data
 */
static void print_ident(const unsigned char *data)
{
	int i;

	printf("ELF Header:\n  Magic:   ");
	for (i = 0; i < EI_NIDENT; i++)
		printf("%s%02x", i ? " " : "", data[i]);
	printf("\n  %-34s %s\n", "Class:",
	       data[EI_CLASS] == ELFCLASS64 ? "ELF64" : "ELF32");
	printf("  %-34s %s\n", "Data:",
	       data[EI_DATA] == ELFDATA2MSB ?
	       "2's complement, big endian" : "2's complement, little endian");
	printf("  %-34s %u%s\n", "Version:", data[EI_VERSION],
	       data[EI_VERSION] == EV_CURRENT ? " (current)" : " <unknown>");
	print_osabi(data[EI_OSABI]);
	printf("  %-34s %u\n", "ABI Version:", data[EI_ABIVERSION]);
}

/**
 * print_details - Prints ELF type and entry point address
 * @data: ELF header data
 */
static void print_details(const unsigned char *data)
{
	const char *types[] = {"NONE (None)", "REL (Relocatable file)",
		"EXEC (Executable file)", "DYN (Shared object file)",
		"CORE (Core file)"};
	unsigned long type = 0, entry = 0;
	int big, width, i;

	big = (data[EI_DATA] == ELFDATA2MSB);
	width = data[EI_CLASS] == ELFCLASS64 ? 8 : 4;
	for (i = 0; i < 2; i++)
	{
		if (big)
			type = (type << 8) | data[16 + i];
		else
			type |= (unsigned long)data[16 + i] << (8 * i);
	}
	for (i = 0; i < width; i++)
	{
		if (big)
			entry = (entry << 8) | data[24 + i];
		else
			entry |= (unsigned long)data[24 + i] << (8 * i);
	}
	printf("  %-34s %s\n", "Type:",
	       type <= ET_CORE ? types[type] : "<unknown>");
	printf("  %-34s 0x%lx\n", "Entry point address:", entry);
}

/**
 * main - Reads and displays an ELF file header
 * @argc: Argument count
 * @argv: Argument values
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	unsigned char header[64];
	ssize_t count;
	int fd;

	if (argc != 2)
		fail("Usage: elf_header", "elf_filename");
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		fail("Cannot open", argv[1]);
	count = read(fd, header, sizeof(header));
	if (count < EI_NIDENT || header[0] != ELFMAG0 ||
	    header[1] != ELFMAG1 || header[2] != ELFMAG2 ||
	    header[3] != ELFMAG3)
		fail("Not an ELF file:", argv[1]);
	if ((header[EI_CLASS] != ELFCLASS32 &&
	     header[EI_CLASS] != ELFCLASS64) ||
	    (header[EI_DATA] != ELFDATA2LSB &&
	     header[EI_DATA] != ELFDATA2MSB) ||
	    count < (header[EI_CLASS] == ELFCLASS64 ? 64 : 52))
		fail("Invalid ELF header:", argv[1]);
	if (close(fd) == -1)
		fail("Cannot close", argv[1]);
	print_ident(header);
	print_details(header);
	return (0);
}

