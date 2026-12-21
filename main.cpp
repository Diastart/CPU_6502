#include <stdio.h>
#include <stdlib.h>
#include <cstdint>

// https://en.wikipedia.org/wiki/C_data_types
	using	Byte = unsigned char; // 8bits = 1byte
	using	Word = unsigned short; // 16bits = 1word
	using	u32 = std::uint32_t;

struct	Mem
{
	static constexpr u32	MAX_MEM = 1024 * 64;
	Byte	Data[MAX_MEM];

	void	Initialise()
	{
		for (u32 i = 0; i < MAX_MEM; i++)
		{
			Data[i] = 0;
		}
	};
};


struct	StatusFlags
{
	Byte C : 1; // bit 0 Carry
	Byte Z : 1; // bit 1 Zero
	Byte I : 1; // bit 2 Interrupt disable
	Byte D : 1; // bit 3 Decimal
	Byte B : 1; // bit 4 Break
	Byte   : 1; // bit 5 unused
	Byte V : 1; // bit 6 Overflow
	Byte N : 1; // bit 7 Negative
};


struct	CPU
{
	// https://www.masswerk.at/6502/6502_instruction_set.html the Registers part
	Word		PC; // Program Counter
	Byte		SP; // Stack Pointer
	Byte		AC; // Accumulator
	Byte		X; // Index register X
	Byte		Y; // Index register Y
	StatusFlags	SR; // Process Status

	void	Reset(Mem& mem)
	{
		PC = 0xFFFC;
		SP = 0xFF;
		SR = {}; // all flags are zero
		AC = X = Y = 0;
		mem.Initialise();
	};
};

int	main()
{
	Mem	mem;
	CPU	cpu;
	cpu.Reset(mem);
	return (0);
}