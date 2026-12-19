
#include <elf.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * fail - Displays an error and exits
 * @message: Error description
 * @filename: File involved in the error
 */
static void fail(const char *message, const char *filename)
{
	dprintf(STDERR_FILENO, "Error: %s %s\n", message, filename);
	exit(98);
}

/**
 * get_number - Decodes an integer from an ELF header
 * @data: Raw header data
 * @offset: First byte of the integer
 * @count: Number of bytes
 * @big: Nonzero if the file is big-endian
 *
 * Return: Decoded integer
 */
static unsigned long get_number(const unsigned char *data,
				int offset, int count, int big)
{
	unsigned long value = 0;
	int i;

	for (i = 0; i < count; i++)
	{
		if (big)
			value = (value << 8) | data[offset + i];
		else
			value |= (unsigned long)data[offset + i] << (8 * i);
	}
	return (value);
}

/**
 * osabi_name - Returns the operating system ABI description
 * @abi: ELF OS/ABI value
 *
 * Return: Description of the OS/ABI
 */
static const char *osabi_name(unsigned char abi)
{
	switch (abi)
	{
	case ELFOSABI_SYSV: return ("UNIX - System V");
	case ELFOSABI_HPUX: return ("UNIX - HP-UX");
	case ELFOSABI_NETBSD: return ("UNIX - NetBSD");
	case ELFOSABI_GNU: return ("UNIX - GNU");
	case ELFOSABI_SOLARIS: return ("UNIX - Solaris");
	case ELFOSABI_AIX: return ("UNIX - AIX");
	case ELFOSABI_IRIX: return ("UNIX - IRIX");
	case ELFOSABI_FREEBSD: return ("UNIX - FreeBSD");
	case ELFOSABI_TRU64: return ("UNIX - TRU64");
	case ELFOSABI_ARM: return ("ARM");
	case ELFOSABI_STANDALONE: return ("Standalone App");
	default: return ("<unknown>");
	}
}

/**
 * type_name - Returns an ELF file type description
 * @type: ELF file type number
 *
 * Return: Description of the file type
 */
static const char *type_name(unsigned long type)
{
	switch (type)
	{
	case ET_NONE: return ("NONE (None)");
	case ET_REL: return ("REL (Relocatable file)");
	case ET_EXEC: return ("EXEC (Executable file)");
	case ET_DYN: return ("DYN (Shared object file)");
	case ET_CORE: return ("CORE (Core file)");
	default: return ("<unknown>");
	}
}

/**
 * print_ident - Displays ELF identification fields
 * @data: Raw ELF header
 */
static void print_ident(const unsigned char *data)
{
	int i;

	printf("ELF Header:\n  Magic:   ");
	for (i = 0; i < EI_NIDENT; i++)
		printf("%s%02x", i ? " " : "", data[i]);
	printf("\n");
	printf("  %-34s %s\n", "Class:",
	       data[EI_CLASS] == ELFCLASS64 ? "ELF64" : "ELF32");
	printf("  %-34s %s\n", "Data:",
	       data[EI_DATA] == ELFDATA2MSB ?
	       "2's complement, big endian" : "2's complement, little endian");
	printf("  %-34s %u (current)\n", "Version:", data[EI_VERSION]);
	printf("  %-34s %s\n", "OS/ABI:", osabi_name(data[EI_OSABI]));
	printf("  %-34s %u\n", "ABI Version:", data[EI_ABIVERSION]);
}

/**
 * print_header - Displays the requested ELF header fields
 * @data: Raw ELF header
 */
static void print_header(const unsigned char *data)
{
	unsigned long type, entry;
	int big, width;

	big = (data[EI_DATA] == ELFDATA2MSB);
	width = (data[EI_CLASS] == ELFCLASS64) ? 8 : 4;
	type = get_number(data, 16, 2, big);
	entry = get_number(data, 24, width, big);
	print_ident(data);
	printf("  %-34s %s\n", "Type:", type_name(type));
	printf("  %-34s 0x%lx\n", "Entry point address:", entry);
}

/**
 * main - Displays ELF header details from a file
 * @argc: Number of command-line arguments
 * @argv: Command-line argument strings
 *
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
	print_header(header);
	return (0);
}

