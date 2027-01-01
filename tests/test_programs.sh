#!/usr/bin/env bash
# Tests the tools with small generated input files.
#
# Version: 20270101

EXIT_SUCCESS=0;
EXIT_FAILURE=1;
EXIT_IGNORE=77;

# Writes a file with the bytes of a hexadecimal string.
#
# Arguments:
#   a string containing the name of the file
#   a string containing the hexadecimal representation of the data
#
write_file()
{
	local FILENAME=$1;
	local DATA=$2;
	local OFFSET=0;
	local ESCAPED="";

	while test ${OFFSET} -lt ${#DATA};
	do
		ESCAPED="${ESCAPED}\\$(printf '%03o' "0x${DATA:${OFFSET}:2}")";

		OFFSET=$(( OFFSET + 2 ));
	done

	printf "${ESCAPED}" > "${FILENAME}";
}

# Runs a tool and writes its output to output.log and error.log.
#
# Arguments:
#   a string containing the name of the tool
#   the arguments of the tool
#
execute_tool()
{
	local TOOL_EXECUTABLE="${TOOLS_DIRECTORY}/$1";
	shift 1;

	if ! test -x "${TOOL_EXECUTABLE}";
	then
		TOOL_EXECUTABLE="${TOOL_EXECUTABLE}.exe";
	fi

	"${TOOL_EXECUTABLE}" "$@" > output.log 2> error.log;
}

# Runs a tool and checks its exit code.
#
# Arguments:
#   the expected exit code
#   a string containing the name of the tool
#   the arguments of the tool
#
run_tool()
{
	local EXPECTED_RESULT=$1;
	local TOOL_NAME=$2;
	shift 2;

	execute_tool ${TOOL_NAME} "$@";
	local RESULT=$?;

	if test ${RESULT} -ne ${EXPECTED_RESULT};
	then
		echo "Testing: ${TOOL_NAME} $* (FAIL) exit code: ${RESULT} != ${EXPECTED_RESULT}";

		cat output.log error.log | tail -n 20;

		exit ${EXIT_FAILURE};
	fi
}

# Checks that the output of the last tool contains a string.
#
# Arguments:
#   a string that is expected in stdout or stderr
#
expect_output()
{
	if ! cat output.log error.log | grep -F -e "$1" > /dev/null;
	then
		echo "Missing output: $1 (FAIL)";

		cat output.log error.log | tail -n 20;

		exit ${EXIT_FAILURE};
	fi
}

# Runs a tool with a method that depends on the build.
#
# Arguments:
#   a string that is expected in the output if the method is not supported
#   a string containing the name of the tool
#   the arguments of the tool
#
# Returns 0 if the method is supported or 1 if not
#
run_optional_tool()
{
	local MISSING_OUTPUT=$1;
	shift 1;

	if execute_tool "$@";
	then
		return 0;
	fi
	expect_output "${MISSING_OUTPUT}";

	return 1;
}

# Checks the content of a file.
#
# Arguments:
#   a string containing the name of the file
#   a string containing the hexadecimal representation of the expected data
#
expect_file()
{
	local DATA=`od -A n -v -t x1 "$1" | tr -d ' \n'`;

	if test "${DATA}" != "$2";
	then
		echo "Unexpected content of: $1 (FAIL) ${DATA} != $2";

		exit ${EXIT_FAILURE};
	fi
}

# Checks that 2 files have the same content.
#
expect_same_file()
{
	if ! cmp "$1" "$2";
	then
		echo "Files differ: $1 $2 (FAIL)";

		exit ${EXIT_FAILURE};
	fi
}

# Tests the options that every tool with getopt supports.
#
# Arguments:
#   a string containing the name of the tool
#
test_common_options()
{
	local TOOL_NAME=$1;

	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} -h;
	expect_output "Usage: ${TOOL_NAME}";

	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} -V;
	expect_output "Copyright";

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} -Z;
	expect_output "Invalid argument";

	run_tool ${EXIT_FAILURE} ${TOOL_NAME};
	expect_output "Missing";
}

# Tests a tool with a source file that does not exist.
#
# Arguments:
#   a string containing the name of the tool
#   the options the tool requires
#
test_missing_source()
{
	run_tool ${EXIT_FAILURE} "$@" missing_file;
	expect_output "Unable to open";
}

# Tests a tool with a source file that does not exist and one that is empty.
#
# Arguments:
#   a string containing the name of the tool
#   the options the tool requires
#
test_source_errors()
{
	test_missing_source "$@";

	run_tool ${EXIT_FAILURE} "$@" empty_file;
	expect_output "size value is";
}

# Tests a checksum tool.
#
# Arguments:
#   a string containing the name of the tool
#   a string containing the name of the source file
#   a string that is expected in the output
#   the options of the tool
#
test_checksum()
{
	local TOOL_NAME=$1;
	local SOURCE=$2;
	local EXPECTED_OUTPUT=$3;
	shift 3;

	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} "$@" ${SOURCE};
	expect_output "${EXPECTED_OUTPUT}";
}

test_checksum_tools()
{
	# "123456789" and "12345678\0"
	write_file digits 313233343536373839;
	write_file terminated 313233343536373800;
	write_file prefixed 787831323334353637383979;
	write_file word 61626364;
	write_file words 6162636465666768;
	write_file one 01;
	write_file high 80;

	local TOOL_NAME;

	for TOOL_NAME in adler32sum crc32sum crc64sum xor32sum xor64sum;
	do
		test_common_options ${TOOL_NAME};
		test_source_errors ${TOOL_NAME};
	done

	# The Fletcher tools only read the source file when a size is set.
	for TOOL_NAME in fletcher32sum fletcher64sum;
	do
		test_common_options ${TOOL_NAME};

		test_missing_source ${TOOL_NAME} -s 8;
	done

	for TOOL_NAME in adler32sum crc32sum crc64sum fletcher32sum fletcher64sum xor32sum xor64sum;
	do
		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s 8 -o -1 words;
		expect_output "Unable to seek offset";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s 64 words;
		expect_output "Unable to read from source file";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s -1 words;
		expect_output "exceeds maximum";
	done

	test_checksum adler32sum digits "(0x091e01de)" -i 1;
	test_checksum adler32sum prefixed "(0x091e01de)" -i 1 -o 2 -s 9 -v;

	local METHOD;

	for METHOD in -1 -2 -3 -4;
	do
		test_checksum adler32sum digits "(0x091e01de)" ${METHOD} -i 1;
	done

	# The zlib method depends on the build.
	if run_optional_tool "Missing zlib" adler32sum -5 -i 1 digits;
	then
		expect_output "(0x091e01de)";
	fi

	test_checksum crc32sum digits "(0xcbf43926)";
	test_checksum crc32sum prefixed "(0xcbf43926)" -2 -o 2 -s 9 -v;
	test_checksum crc32sum digits "(0x2dfd2d88)" -w;
	# The reversed Castagnoli polynomial
	test_checksum crc32sum digits "(0xe3069283)" -p 2197175160;
	test_checksum crc32sum terminated "(0x94f1b12e)" -1;
	test_checksum crc32sum digits "Match between CRC-32" -c 3421780262;
	test_checksum crc32sum digits "Single bit-error in bit: 0 of CRC-32" -c 3421780263;
	test_checksum crc32sum digits "Mismatch between CRC-32" -c 0;

	# A single byte gives the entry of the table of that byte value.
	test_checksum crc64sum one "(0x809e8a2969451e9)" -1 -v;
	test_checksum crc64sum high "(0x9a6c9329ac4bc9b5)" -2;

	test_checksum fletcher32sum words "(0x0df80324)" -s 8;
	test_checksum fletcher32sum words "(0x0df80324)" -i 0 -o 0 -s 8 -v;

	test_checksum fletcher64sum words "(0x312e2b28cccac8c6)" -s 8;
	test_checksum fletcher64sum words "(0x312e2b28cccac8c6)" -i 0 -o 0 -s 8 -v;

	run_tool ${EXIT_FAILURE} fletcher64sum -s 9 digits;
	expect_output "Unable to calculate";

	test_checksum xor32sum words "(0x0c040404)" -1;
	test_checksum xor32sum words "(0x0c040404)" -2 -i 0 -o 0 -s 8 -v;
	test_checksum xor64sum words "(0x6867666564636261)" -1;
	test_checksum xor64sum word "(0x64636261)" -2 -i 0 -o 0 -s 4 -v;
}

# Tests a decompression tool that writes to a file named after the source.
#
# Arguments:
#   a string containing the name of the tool
#   a string containing the hexadecimal representation of the compressed data
#   a string containing the hexadecimal representation of the uncompressed data
#   the options of the tool
#
test_decompression()
{
	local TOOL_NAME=$1;
	local SOURCE="${TOOL_NAME}_input";
	local EXPECTED_DATA=$3;

	write_file ${SOURCE} "$2";
	write_file ${SOURCE}_prefixed "7878$2";
	shift 3;

	test_common_options ${TOOL_NAME};
	test_source_errors ${TOOL_NAME} "$@";

	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} "$@" ${SOURCE};
	expect_output "SUCCESS";
	expect_file ${SOURCE}.${TOOL_NAME}ed "${EXPECTED_DATA}";

	local SOURCE_SIZE=`wc -c < ${SOURCE} | tr -d ' '`;

	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} "$@" -o 2 -s ${SOURCE_SIZE} -v ${SOURCE}_prefixed;
	expect_file ${SOURCE}_prefixed.${TOOL_NAME}ed "${EXPECTED_DATA}";

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" -o -1 ${SOURCE};
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" -s 4096 ${SOURCE};
	expect_output "Unable to read from source file";

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" -s -1 ${SOURCE};
	expect_output "exceeds maximum";

	# A directory cannot be opened as the destination file.
	rm -f ${SOURCE}.${TOOL_NAME}ed;
	mkdir ${SOURCE}.${TOOL_NAME}ed;

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" ${SOURCE};
	expect_output "Unable to open destination file";

	# The destination filename is limited to 128 characters.
	local LONG_NAME=`printf '%0120d' 0`;

	cp ${SOURCE} ${LONG_NAME};

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" ${LONG_NAME};
	expect_output "Unable to set destination filename";
}

test_decompression_tools()
{
	# A literal run of "abcd"
	test_decompression adcdecompress 8361626364 61626364 -d 64;
	# A small literal "abcd" and the end-of-stream opcode
	test_decompression lzvndecompress e461626364060000000000000000 61626364 -d 64;
	# An uncompressed LZFSE block with "abcd"
	test_decompression lzfsedecompress 6276782d040000006162636462767824 61626364 -d 64;

	# "ASCII 7-bit" packed "ABCDEFGHI"
	# The ascii7decompress tool only prints the uncompressed data.
	write_file ascii7 41c221b1683c2293;
	write_file ascii7_prefixed 787841c221b1683c2293;

	test_common_options ascii7decompress;
	test_source_errors ascii7decompress;

	run_tool ${EXIT_SUCCESS} ascii7decompress -d 64 ascii7;
	expect_output "ABCDEFGH I";

	run_tool ${EXIT_SUCCESS} ascii7decompress -o 2 -s 8 -v ascii7_prefixed;
	expect_output "ABCDEFGH I";

	run_tool ${EXIT_FAILURE} ascii7decompress -d 4 ascii7;
	expect_output "Unable to decompress";

	run_tool ${EXIT_FAILURE} ascii7decompress -o -1 ascii7;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} ascii7decompress -s 4096 ascii7;
	expect_output "Unable to read from source file";

	run_tool ${EXIT_FAILURE} ascii7decompress -s -1 ascii7;
	expect_output "exceeds maximum";

	local TOOL_NAME;

	for TOOL_NAME in adcdecompress lzvndecompress lzfsedecompress;
	do
		write_file corrupted e46162;

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -d 64 corrupted;
	done

	# A BZip2 stream of "aaaaaaaaaa"
	local BZIP2_DATA="425a68313141592653595978d18b00000241000100200020002100820b1772453850905978d18b";

	test_decompression bz2decompress ${BZIP2_DATA} 61616161616161616161 -d 64;

	run_tool ${EXIT_FAILURE} bz2decompress -d 4 bz2decompress_input_prefixed;
	write_file corrupted 425a68;
	run_tool ${EXIT_FAILURE} bz2decompress -2 corrupted;
	expect_output "Unable to decompress";

	# The libbz2 method depends on the build.
	write_file bzip2_input ${BZIP2_DATA};

	if run_optional_tool "Missing bzlib" bz2decompress -1 -d 64 bzip2_input;
	then
		expect_file bzip2_input.bz2decompressed 61616161616161616161;
	fi

	# A zlib stream with a dynamic Huffman block of "ababa"
	local ZLIB_DATA="78010dc3b76d000000c3b05ba5ff8f9054700305ba01e8";

	test_decompression zdecompress ${ZLIB_DATA} 6162616261;

	write_file corrupted 78da0700;

	run_tool ${EXIT_FAILURE} zdecompress -2 corrupted;
	expect_output "Unable to decompress";

	# The zlib method depends on the build.
	write_file zlib_input ${ZLIB_DATA};

	if run_optional_tool "Missing zlib" zdecompress -1 zlib_input;
	then
		expect_file zlib_input.zdecompressed 6162616261;

		run_tool ${EXIT_FAILURE} zdecompress -1 corrupted;
		expect_output "Unable to decompress";

		write_file text 616263616263616263616263;

		run_tool ${EXIT_SUCCESS} zcompress -1 -l 9 -v text;
		run_tool ${EXIT_SUCCESS} zdecompress -1 text.zcompressed;
		expect_same_file text text.zcompressed.zdecompressed;

		# The tools do not truncate an existing destination file.
		rm -f text.zcompressed text.zcompressed.zdecompressed;

		run_tool ${EXIT_SUCCESS} zcompress -1 -o 3 -s 9 text;
		run_tool ${EXIT_SUCCESS} zdecompress -1 text.zcompressed;
		expect_file text.zcompressed.zdecompressed 616263616263616263;

		rm -f text.zcompressed;
		mkdir text.zcompressed;

		run_tool ${EXIT_FAILURE} zcompress -1 text;
		expect_output "Unable to open destination file";

		local LONG_NAME=`printf '%0120d' 1`;

		cp text ${LONG_NAME};

		run_tool ${EXIT_FAILURE} zcompress -1 ${LONG_NAME};
		expect_output "Unable to set destination filename";
	fi

	test_common_options zcompress;
	test_source_errors zcompress;

	write_file text 616263616263;

	# The internal compression method is not implemented.
	run_tool ${EXIT_FAILURE} zcompress -2 text;
	expect_output "Unable to compress";

	run_tool ${EXIT_FAILURE} zcompress -o -1 text;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} zcompress -s 4096 text;
	expect_output "Unable to read from source file";

	run_tool ${EXIT_FAILURE} zcompress -s -1 text;
	expect_output "exceeds maximum";

	test_common_options lzmadecompress;
	test_source_errors lzmadecompress;

	# An XZ stream header without blocks
	write_file xz fd377a585a000004e6d6b446;

	run_tool ${EXIT_FAILURE} lzmadecompress -2 -d 64 -v xz;
	expect_output "Unable to decompress";

	run_tool ${EXIT_FAILURE} lzmadecompress -o -1 xz;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} lzmadecompress -s 4096 xz;
	expect_output "Unable to read from source file";

	run_tool ${EXIT_FAILURE} lzmadecompress -s -1 xz;
	expect_output "exceeds maximum";

	# The compressed RTF example of [MS-OXRTFCP]
	local LZFU_DATA="2d0000002b0000004c5a4675f1c5c7a703000a007263706731323542320af32068656c090020627705b06c647d0a800fa0";

	write_file lzfu ${LZFU_DATA};

	test_common_options lzfudecompress;
	test_source_errors lzfudecompress;

	run_tool ${EXIT_SUCCESS} lzfudecompress -v lzfu;
	expect_output "SUCCESS";
	expect_file lzfu.lzfudecompressed 7b5c727466315c616e73695c616e7369637067313235325c706172642068656c6c6f20776f726c647d0d0a0000;

	run_tool ${EXIT_FAILURE} lzfudecompress -o -1 lzfu;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} lzfudecompress -s 4096 lzfu;
	expect_output "Unable to read from source file";

	run_tool ${EXIT_FAILURE} lzfudecompress -s -1 lzfu;
	expect_output "exceeds maximum";

	write_file corrupted 100000000200000078787878000000000000000000;

	run_tool ${EXIT_FAILURE} lzfudecompress corrupted;
	expect_output "Unable to";

	rm -f lzfu.lzfudecompressed;
	mkdir lzfu.lzfudecompressed;

	run_tool ${EXIT_FAILURE} lzfudecompress lzfu;
	expect_output "Unable to open destination file";

	local LONG_NAME=`printf '%0120d' 2`;

	cp lzfu ${LONG_NAME};

	run_tool ${EXIT_FAILURE} lzfudecompress ${LONG_NAME};
	expect_output "Unable to set destination filename";
}

# Tests a decompression tool that writes to the target of the -t option.
#
# Arguments:
#   a string containing the name of the tool
#   a string containing the hexadecimal representation of the compressed data
#   a string containing the hexadecimal representation of the uncompressed data
#   the options of the tool
#
test_decompression_to_target()
{
	local TOOL_NAME=$1;
	local SOURCE="${TOOL_NAME}_input";
	local EXPECTED_DATA=$3;

	write_file ${SOURCE} "$2";
	write_file ${SOURCE}_prefixed "7878$2";
	shift 3;

	test_common_options ${TOOL_NAME};

	test_missing_source ${TOOL_NAME};

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} empty_file;
	expect_output "FAILURE";

	rm -f target;

	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} "$@" -t target ${SOURCE};
	expect_output "SUCCESS";
	expect_file target "${EXPECTED_DATA}";

	local SOURCE_SIZE=`wc -c < ${SOURCE} | tr -d ' '`;

	# Without a target the data is printed.
	run_tool ${EXIT_SUCCESS} ${TOOL_NAME} "$@" -o 2 -s ${SOURCE_SIZE} -v ${SOURCE}_prefixed;
	expect_output "data:";

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" -o -1 ${SOURCE};

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" -s 4096 ${SOURCE};
	expect_output "Unable to read from source file";

	mkdir -p target_directory;

	run_tool ${EXIT_FAILURE} ${TOOL_NAME} "$@" -t target_directory ${SOURCE};
}

test_windows_decompression_tools()
{
	# An uncompressed LZNT1 chunk with "abcd"
	test_decompression_to_target lznt1decompress 033061626364 61626364 -d 64;

	write_file corrupted 03b0ff;

	run_tool ${EXIT_FAILURE} lznt1decompress corrupted;
	expect_output "Unable to decompress";

	# 4 LZXPRESS literals
	test_decompression_to_target lzxpressdecompress ffffff0f61626364 61626364 -1 -d 64;

	write_file corrupted ffffffff0000;

	run_tool ${EXIT_FAILURE} lzxpressdecompress corrupted;
	expect_output "Unable to decompress";

	# LZXPRESS Huffman data where every symbol uses 9 bits
	local HUFFMAN_DATA="";
	local OFFSET;

	for (( OFFSET = 0; OFFSET < 256; OFFSET++ ));
	do
		HUFFMAN_DATA="${HUFFMAN_DATA}99";
	done

	write_file huffman "${HUFFMAN_DATA}9830668c11132d8e00800000";

	run_tool ${EXIT_SUCCESS} lzxpressdecompress -2 -d 15 -t huffman_target huffman;
	expect_file huffman_target 616263616263616263616263616263;

	# An uncompressed LZX block with "ABCDEFGHIJKLMNOP"
	local LZX_DATA="016000000100000001000000010000004142434445464748494a4b4c4d4e4f50";

	test_decompression_to_target lzxdecompress ${LZX_DATA} 4142434445464748494a4b4c4d4e4f50 -d 16;

	run_tool ${EXIT_FAILURE} lzxdecompress -s -1 lzxdecompress_input;
	expect_output "exceeds maximum";

	run_tool ${EXIT_FAILURE} lzxdecompress -o x lzxdecompress_input;
	expect_output "Unable to set source offset";

	run_tool ${EXIT_FAILURE} lzxdecompress -s x lzxdecompress_input;
	expect_output "Unable to set source size";

	write_file corrupted 00;

	run_tool ${EXIT_FAILURE} lzxdecompress corrupted;
	expect_output "Unable to decompress";
}

test_crypt_tools()
{
	local TOOL_NAME;

	write_file plaintext 41747461636b206174206461776e;
	# A NESSIE Serpent test vector with a key of 0x80 followed by zero bytes
	write_file serpent 264e5481eff42a4606abda06c0bfda3d;

	for TOOL_NAME in rc4crypt serpentcrypt;
	do
		test_common_options ${TOOL_NAME};
		test_missing_source ${TOOL_NAME} -k 536563726574;

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} plaintext;
		expect_output "Missing key";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -k zz plaintext;
		expect_output "Unable to retrieve key data";
	done

	# RC4 of "Attack at dawn" with the key "Secret"
	rm -f target;

	run_tool ${EXIT_SUCCESS} rc4crypt -k 536563726574 -t target plaintext;
	expect_file target 45a01f645fc35b383552544b9bf5;

	run_tool ${EXIT_SUCCESS} rc4crypt -k 536563726574 -o 0 -s 14 -v plaintext;
	expect_output "Decrypted data:";

	write_file prefixed_plaintext 787841747461636b206174206461776e;

	rm -f target;

	run_tool ${EXIT_SUCCESS} rc4crypt -k 536563726574 -o 2 -s 14 -t target prefixed_plaintext;
	expect_file target 45a01f645fc35b383552544b9bf5;

	write_file prefixed_serpent 7878264e5481eff42a4606abda06c0bfda3d;

	rm -f target;

	run_tool ${EXIT_SUCCESS} serpentcrypt -k 80000000000000000000000000000000 -o 2 -s 16 -t target prefixed_serpent;
	expect_file target 00000000000000000000000000000000;

	rm -f target;

	run_tool ${EXIT_SUCCESS} serpentcrypt -k 80000000000000000000000000000000 -t target serpent;
	expect_file target 00000000000000000000000000000000;

	run_tool ${EXIT_SUCCESS} serpentcrypt -k 80000000000000000000000000000000 -o 0 -s 16 -v serpent;
	expect_output "Decrypted data:";

	mkdir -p target_directory;

	run_tool ${EXIT_FAILURE} rc4crypt -k 536563726574 -t target_directory plaintext;
	expect_output "Unable to open destination file";

	run_tool ${EXIT_FAILURE} serpentcrypt -k 80000000000000000000000000000000 -t target_directory serpent;
	expect_output "Unable to open destination file";

	run_tool ${EXIT_FAILURE} rc4crypt -k 53 plaintext;
	expect_output "Unable to set key";

	run_tool ${EXIT_FAILURE} serpentcrypt -k 53 serpent;
	expect_output "Unable to set key";

	run_tool ${EXIT_FAILURE} rc4crypt -k 536563726574 -o -1 plaintext;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} rc4crypt -k 536563726574 -s 4096 plaintext;
	expect_output "Unable to read from source file";

	run_tool ${EXIT_FAILURE} serpentcrypt -k 80000000000000000000000000000000 -o -1 serpent;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} serpentcrypt -k 80000000000000000000000000000000 -s 4096 serpent;
	expect_output "Unable to read from source file";
}

# Encodes data with the run-length and XOR obfuscation of Microsoft Search.
#
# Arguments:
#   a string containing the name of the file
#   a string containing the hexadecimal representation of the decoded data
#
write_mssearch_file()
{
	local DATA=$2;
	local SIZE=$(( ${#DATA} / 2 ));
	local BITMASK=$(( 0x05000113 ^ SIZE ));
	local ENCODED_DATA="";
	local OFFSET;

	for (( OFFSET = 0; OFFSET < SIZE; OFFSET++ ));
	do
		local VALUE=$(( 0x${DATA:$(( OFFSET * 2 )):2} ^ ( ( BITMASK >> ( 8 * ( OFFSET % 4 ) ) ) & 0xff ) ^ ( OFFSET & 0xff ) ));

		ENCODED_DATA="${ENCODED_DATA}$(printf '%02x' ${VALUE})";
	done

	write_file $1 ${ENCODED_DATA};
}

test_mssearchdecode()
{
	test_common_options mssearchdecode;
	test_missing_source mssearchdecode;

	# Type 0: run-length compressed UTF-16 string "abc"
	write_mssearch_file run_length 000300616263;

	run_tool ${EXIT_SUCCESS} mssearchdecode -v run_length;
	expect_output "decompressed data: abc";

	# A string that ends in the first half of a surrogate pair is cut off.
	write_mssearch_file surrogate 0001006101d83d00;

	run_tool ${EXIT_SUCCESS} mssearchdecode surrogate;
	expect_output "decompressed data: a";

	# Type 1: byte stream
	write_mssearch_file byte_stream 01616263;

	run_tool ${EXIT_SUCCESS} mssearchdecode byte_stream;
	expect_output "SUCCESS";

	# Type 4: uncompressed data
	write_mssearch_file uncompressed 04616263;

	run_tool ${EXIT_SUCCESS} mssearchdecode -o 0 -s 4 uncompressed;
	expect_output "decompressed data:";

	# Type 2: byte-indexed compressed run-length compressed UTF-16 string "abc"
	local BYTE_INDEXED_DATA="020500";
	local OFFSET;

	for (( OFFSET = 0; OFFSET < 256; OFFSET++ ));
	do
		BYTE_INDEXED_DATA="${BYTE_INDEXED_DATA}99";
	done

	# 9-bit literals 0x03, 0x00, "abc" and the end-of-stream symbol 256
	write_mssearch_file byte_indexed "${BYTE_INDEXED_DATA}8001260c1c2300000000";

	run_tool ${EXIT_SUCCESS} mssearchdecode byte_indexed;
	expect_output "decompressed data: abc";

	# Type 8 is not supported.
	write_mssearch_file unsupported 08616263;

	run_tool ${EXIT_FAILURE} mssearchdecode unsupported;
	expect_output "Unsupported compression type";

	# Byte-indexed data with an empty code size table
	local CORRUPTED_DATA="020500";

	for (( OFFSET = 0; OFFSET < 260; OFFSET++ ));
	do
		CORRUPTED_DATA="${CORRUPTED_DATA}00";
	done

	write_mssearch_file corrupted ${CORRUPTED_DATA};

	run_tool ${EXIT_FAILURE} mssearchdecode corrupted;
	expect_output "Unable to decompress byte-index compressed data";

	run_tool ${EXIT_FAILURE} mssearchdecode -o -1 run_length;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} mssearchdecode -s 4096 run_length;
	expect_output "Unable to read from source file";

	local LONG_NAME=`printf '%0120d' 3`;

	cp run_length ${LONG_NAME};

	run_tool ${EXIT_FAILURE} mssearchdecode ${LONG_NAME};
	expect_output "Unable to set destination filename";
}

test_information_tools()
{
	test_common_options banalyze;
	test_source_errors banalyze;

	write_file abc 616263;

	run_tool ${EXIT_SUCCESS} banalyze abc;
	expect_output "block 0x00000000 - 0x00000003: byte entropy: 1.584963";

	run_tool ${EXIT_SUCCESS} banalyze -2 abc;
	expect_output "MD5: 900150983cd24fb0d6963f7d28e17f72";

	write_file blocks 787861616162626262;

	run_tool ${EXIT_SUCCESS} banalyze -1 -b 4 -o 2 -s 7 -v blocks;
	expect_output "block 0x00000002 - 0x00000006: byte entropy: 0.811278";
	expect_output "block 0x00000006 - 0x00000009: byte entropy: 0.000000";

	run_tool ${EXIT_SUCCESS} banalyze -r -b 4 -o 2 -s 7 blocks;
	expect_output "block 0x00000000 - 0x00000004: byte entropy: 0.811278";

	run_tool ${EXIT_FAILURE} banalyze -b -1 abc;
	expect_output "exceeds maximum";

	run_tool ${EXIT_FAILURE} banalyze -s -1 abc;
	expect_output "exceeds maximum";

	run_tool ${EXIT_FAILURE} banalyze -o -1 abc;
	expect_output "Unable to seek offset";

	run_tool ${EXIT_FAILURE} banalyze -s 4096 abc;
	expect_output "Unable to read block";

	test_common_options plistinfo;
	test_missing_source plistinfo;

	printf '<?xml version="1.0" encoding="UTF-8"?>\n<plist version="1.0">\n<dict>\n<key>a</key>\n<string>b</string>\n</dict>\n</plist>\n' > plist;

	run_tool ${EXIT_SUCCESS} plistinfo -v plist;

	# A binary XML fragment with the element <a>b</a>
	write_file binary_xml 0f01010001ffff180000000f000000000000000000010061000000020501010062000400000000;

	test_common_options wevtinfo;
	test_source_errors wevtinfo;

	run_tool ${EXIT_SUCCESS} wevtinfo -v binary_xml;

	write_file corrupted ffffffffffffffffffff;

	local TOOL_NAME;

	for TOOL_NAME in plistinfo wevtinfo;
	do
		run_tool ${EXIT_FAILURE} ${TOOL_NAME} corrupted;
		expect_output "Unable to read";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -o -1 corrupted;
		expect_output "Unable to seek offset";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s 4096 corrupted;
		expect_output "Unable to read from source file";

	done

	run_tool ${EXIT_FAILURE} wevtinfo -s -1 corrupted;
	expect_output "exceeds maximum";

	test_common_options unicodetouch;

	run_tool ${EXIT_SUCCESS} unicodetouch -v 67;

	if ! test -f "unicode_U+00000043_C";
	then
		echo "Missing file created by unicodetouch (FAIL)";

		exit ${EXIT_FAILURE};
	fi

	# Creates a file named after the character U+00000041.
	run_tool ${EXIT_SUCCESS} unicodetouch 65;

	if ! test -f "unicode_U+00000041_A";
	then
		echo "Missing file created by unicodetouch (FAIL)";

		exit ${EXIT_FAILURE};
	fi

	mkdir "unicode_U+00000042_B";

	run_tool ${EXIT_FAILURE} unicodetouch 66;
	expect_output "Unable to open target file";

	run_tool ${EXIT_FAILURE} unicodetouch -- -1;
	expect_output "Unable to create Unicode character string";
}

# The Windows tools change the system on which they run, only test their
# behavior on other systems.
test_winapi_tools()
{
	case `uname -s` in
		CYGWIN* | MINGW* | MSYS* )
			return;;
	esac

	local TOOL_NAME;

	for TOOL_NAME in winshellfolder winshelllink;
	do
		run_tool ${EXIT_SUCCESS} ${TOOL_NAME} -h;
		expect_output "Usage: ${TOOL_NAME}";

		run_tool ${EXIT_SUCCESS} ${TOOL_NAME} -V;
		expect_output "Copyright";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -Z;
		expect_output "Invalid argument";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} path;
		expect_output "WINAPI";
	done

	run_tool ${EXIT_SUCCESS} winregsave -h;
	expect_output "Usage: winregsave";

	run_tool ${EXIT_SUCCESS} winregsave -V;
	expect_output "Copyright";

	run_tool ${EXIT_FAILURE} winregsave -Z;
	expect_output "Invalid argument";

	run_tool ${EXIT_FAILURE} winregsave;
	expect_output "Missing key path";

	run_tool ${EXIT_FAILURE} winregsave key target;
	expect_output "WINAPI";
}

test_unabase()
{
	run_tool ${EXIT_SUCCESS} unabase -h;
	expect_output "Usage: unabase";

	run_tool ${EXIT_SUCCESS} unabase -V;
	expect_output "Copyright";

	run_tool ${EXIT_FAILURE} unabase -Z;
	expect_output "Invalid argument";

	run_tool ${EXIT_FAILURE} unabase;
	expect_output "Missing source";

	run_tool ${EXIT_FAILURE} unabase source;
	expect_output "Missing destination";

	# 44 bytes, which encode to a single line
	printf 'Hello World, this is unabase.\nSecond line.\n' > text;

	local ENCODING;

	for ENCODING in base16 base32 base64;
	do
		run_tool ${EXIT_SUCCESS} unabase -e ${ENCODING} text ${ENCODING};
		expect_output "unabase: SUCCESS";

		rm -f decoded;

		run_tool ${EXIT_SUCCESS} unabase -q -e ${ENCODING} -m decode ${ENCODING} decoded;
		expect_same_file text decoded;
	done

	printf 'foobar' > foobar;

	rm -f encoded decoded;

	run_tool ${EXIT_SUCCESS} unabase -q foobar encoded;
	expect_file encoded 5a6d3976596d46790a;

	rm -f encoded decoded;

	run_tool ${EXIT_SUCCESS} unabase -q -m encode -e base32hex -v foobar encoded;
	expect_file encoded 43504e4d554f4a3145383d3d3d3d3d3d0a;

	rm -f encoded decoded;

	run_tool ${EXIT_SUCCESS} unabase -q -e base64url foobar encoded;
	expect_file encoded 5a6d3976596d4679;

	rm -f decoded;

	run_tool ${EXIT_SUCCESS} unabase -q -e base64url -m decode encoded decoded;
	expect_same_file foobar decoded;

	# More data than fits in the read buffer of 8 MiB, "00" encodes a zero byte
	dd if=/dev/zero of=zeros bs=1024 count=8200 2> /dev/null;
	dd if=/dev/zero bs=1024 count=16400 2> /dev/null | tr '\000' '0' > characters;

	rm -f encoded decoded;

	run_tool ${EXIT_SUCCESS} unabase -q -e base16 zeros encoded;
	tr -d '\n' < encoded > unwrapped;
	expect_same_file characters unwrapped;

	run_tool ${EXIT_SUCCESS} unabase -q -e base16 -m decode characters decoded;
	expect_same_file zeros decoded;

	run_tool ${EXIT_FAILURE} unabase -e base99 text encoded;
	expect_output "Unable to set encoding";

	run_tool ${EXIT_FAILURE} unabase -m other text encoded;
	expect_output "Unable to set encoding mode";

	run_tool ${EXIT_FAILURE} unabase missing_file encoded;
	expect_output "Unable to open";

	mkdir -p target_directory;

	run_tool ${EXIT_FAILURE} unabase text target_directory;
	expect_output "Unable to open";

	run_tool ${EXIT_FAILURE} unabase -q -m decode text decoded;
}

# Tests exporting UTF-8 text in another format and back.
#
# Arguments:
#   a string containing the format
#   a string containing the hexadecimal representation of the exported data
#
test_unaexport_format()
{
	local FORMAT=$1;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -i utf8 -o ${FORMAT} utf8_text exported;
	expect_output "unaexport: SUCCESS";
	expect_file exported "$2";

	rm -f imported;

	run_tool ${EXIT_SUCCESS} unaexport -q -i ${FORMAT} -B exported imported;
	expect_same_file utf8_text imported;
}

test_unaexport()
{
	run_tool ${EXIT_SUCCESS} unaexport -h;
	expect_output "Usage: unaexport";

	run_tool ${EXIT_SUCCESS} unaexport -V;
	expect_output "Copyright";

	run_tool ${EXIT_SUCCESS} unaexport -l;
	expect_output "windows-1252";

	run_tool ${EXIT_FAILURE} unaexport -Z;
	expect_output "Invalid argument";

	run_tool ${EXIT_FAILURE} unaexport;
	expect_output "Missing source";

	run_tool ${EXIT_FAILURE} unaexport source;
	expect_output "Missing destination";

	# "A", U+00E9, U+20AC, U+1D11E and "\n"
	write_file utf8_text 41c3a9e282acf09d849e0a;

	test_unaexport_format utf8 efbbbf41c3a9e282acf09d849e0a;
	test_unaexport_format utf16be feff004100e920acd834dd1e000a;
	test_unaexport_format utf16le fffe4100e900ac2034d81edd0a00;
	test_unaexport_format utf32be 0000feff00000041000000e9000020ac0001d11e0000000a;
	test_unaexport_format utf32le fffe000041000000e9000000ac2000001ed101000a000000;
	test_unaexport_format utf7 412b414f6b67724e67303352342d0a;

	# The byte order mark determines the format that is detected.
	local FORMAT;

	for FORMAT in utf8 utf16be utf16le utf32be utf32le;
	do
		run_tool ${EXIT_SUCCESS} unaexport -q -i utf8 -o ${FORMAT} utf8_text exported;
		run_tool ${EXIT_SUCCESS} unaexport -q -i auto-detect -B -v exported imported;
		expect_same_file utf8_text imported;
	done

	# "byte_stream" is an alternative spelling of "byte-stream".
	printf 'text\n' > spelled;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B -i byte_stream spelled exported;
	expect_same_file spelled exported;

	# The names of the codepages are listed with the export parameters.
	printf 'text\n' > ascii_text;

	local CODEPAGE;

	for CODEPAGE in ascii iso-8859-1 iso-8859-2 iso-8859-3 iso-8859-4 iso-8859-5 iso-8859-6 iso-8859-7 iso-8859-8 iso-8859-9 iso-8859-10 iso-8859-11 iso-8859-13 iso-8859-14 iso-8859-15 iso-8859-16 koi8-r koi8-u windows-874 windows-932 windows-936 windows-949 windows-950 windows-1250 windows-1251 windows-1252 windows-1253 windows-1254 windows-1255 windows-1256 windows-1257 windows-1258;
	do
		rm -f exported;

		run_tool ${EXIT_SUCCESS} unaexport -B -i byte-stream -c ${CODEPAGE} ascii_text exported;
		expect_output "byte-stream codepage:";
		expect_same_file ascii_text exported;
	done

	# "A", 0xe9 and "\n" in Windows 1252
	write_file byte_stream_text 41e90a;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B -c windows-1252 -i byte-stream byte_stream_text exported;
	expect_file exported 41c3a90a;

	rm -f imported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B -c windows-1252 -i utf8 -o byte-stream exported imported;
	expect_same_file byte_stream_text imported;

	write_file newlines 410a420d0a43;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B -n cr newlines exported;
	expect_file exported 410d420d43;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B -n lf newlines exported;
	expect_file exported 410a420a43;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -n crlf -B newlines exported;
	expect_file exported 410d0a420d0a43;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B -n none newlines exported;
	expect_same_file newlines exported;

	# More data than fits in the read buffer of 8 MiB
	dd if=/dev/zero bs=1024 count=8200 2> /dev/null | tr '\000' 'a' > large;

	rm -f exported;

	run_tool ${EXIT_SUCCESS} unaexport -q -B large exported;
	expect_same_file large exported;

	run_tool ${EXIT_FAILURE} unaexport -i other newlines exported;
	expect_output "Unable to set input format";

	run_tool ${EXIT_FAILURE} unaexport -o other newlines exported;
	expect_output "Unable to set output format";

	run_tool ${EXIT_SUCCESS} unaexport -n other newlines exported;
	expect_output "Unsupported newline conversion defaulting to: none";

	run_tool ${EXIT_FAILURE} unaexport missing_file exported;
	expect_output "Unable to open";

	mkdir -p target_directory;

	run_tool ${EXIT_FAILURE} unaexport newlines target_directory;
	expect_output "Unable to open";
}

# Determines if the tools run on a Windows based system.
#
is_windows()
{
	case `uname -s` in
		CYGWIN* | MINGW* | MSYS* )
			return 0;;
	esac
	return 1;
}

# Writes the compressed data of the decompression tools.
#
write_compressed_files()
{
	write_file adc 8361626364;
	write_file lzvn e461626364060000000000000000;
	write_file lzfse 6276782d040000006162636462767824;
	write_file ascii7 41c221b1683c2293;
	write_file bzip2 425a68313141592653595978d18b00000241000100200020002100820b1772453850905978d18b;
	write_file zlib 78010dc3b76d000000c3b05ba5ff8f9054700305ba01e8;
	write_file lzfu 2d0000002b0000004c5a4675f1c5c7a703000a007263706731323542320af32068656c090020627705b06c647d0a800fa0;
	write_file lznt1 033061626364;
	write_file lzxpress ffffff0f61626364;
	write_file lzx 016000000100000001000000010000004142434445464748494a4b4c4d4e4f50;
	write_file text 616263616263616263616263;
}

# The liblzma method of lzmadecompress depends on the build.
test_liblzma_decompression()
{
	# An XZ stream of "abcabcabc"
	local XZ_DATA="fd377a585a0000016922de360200210116000000742fe5a30100086162636162636162630000000018482d4600011d09936136a69042990d010000000001595a";

	write_file xz ${XZ_DATA};

	if ! run_optional_tool "Missing liblzma" lzmadecompress -1 xz;
	then
		return;
	fi
	expect_output "LZMA decompression:	SUCCESS";
	expect_file xz.lzmadecompressed 616263616263616263;

	write_file xz_prefixed "7878${XZ_DATA}";

	run_tool ${EXIT_SUCCESS} lzmadecompress -1 -d 64 -o 2 -s 64 -v xz_prefixed;
	expect_file xz_prefixed.lzmadecompressed 616263616263616263;

	rm -f xz.lzmadecompressed;
	mkdir xz.lzmadecompressed;

	run_tool ${EXIT_FAILURE} lzmadecompress -1 xz;
	expect_output "Unable to open destination file";

	local LONG_NAME=`printf '%0120d' 5`;

	cp xz ${LONG_NAME};

	run_tool ${EXIT_FAILURE} lzmadecompress -1 ${LONG_NAME};
	expect_output "Unable to set destination filename";
}

# The libbz2 method of bz2decompress depends on the build.
test_libbz2_errors()
{
	write_compressed_files;

	if ! run_optional_tool "Missing bzlib" bz2decompress -1 bzip2;
	then
		return;
	fi
	write_file corrupted 425a6839787878787878787878;

	run_tool ${EXIT_FAILURE} bz2decompress -1 corrupted;
	expect_output "Unable to decompress";
}

# Tests allocations that cannot succeed in a 64-bit address space.
test_allocation_errors()
{
	if is_windows || test "`getconf LONG_BIT 2> /dev/null`" != "64";
	then
		return;
	fi
	# 256 PiB
	local LARGE_SIZE=288230376151711744;

	# Allow AddressSanitizer to fail the allocation like the C library does.
	local -x ASAN_OPTIONS="${ASAN_OPTIONS:+${ASAN_OPTIONS}:}allocator_may_return_null=1";

	write_compressed_files;

	local PAIR;

	for PAIR in adcdecompress:adc adler32sum:text bz2decompress:bzip2 crc32sum:text crc64sum:text fletcher32sum:text fletcher64sum:text lzfsedecompress:lzfse lzfudecompress:lzfu lzmadecompress:text lznt1decompress:lznt1 lzvndecompress:lzvn lzxdecompress:lzx lzxpressdecompress:lzxpress wevtinfo:text xor32sum:text xor64sum:text zcompress:text zdecompress:zlib;
	do
		run_tool ${EXIT_FAILURE} ${PAIR%:*} -s ${LARGE_SIZE} ${PAIR#*:};
		expect_output "Unable to create buffer";
	done

	for PAIR in adcdecompress:adc ascii7decompress:ascii7 bz2decompress:bzip2 lzfsedecompress:lzfse lzmadecompress:text lznt1decompress:lznt1 lzvndecompress:lzvn lzxdecompress:lzx lzxpressdecompress:lzxpress;
	do
		run_tool ${EXIT_FAILURE} ${PAIR%:*} -d ${LARGE_SIZE} ${PAIR#*:};
		expect_output "Unable to create uncompressed data buffer";
	done
}

# Tests writing to a device that has no space left.
test_write_errors()
{
	if is_windows || ! test -c /dev/full;
	then
		return;
	fi
	write_compressed_files;
	write_file serpent 264e5481eff42a4606abda06c0bfda3d;

	local PAIR;
	local TOOL_NAME;
	local SOURCE;

	for PAIR in adcdecompress:adc bz2decompress:bzip2 lzfsedecompress:lzfse lzfudecompress:lzfu lzvndecompress:lzvn zdecompress:zlib;
	do
		TOOL_NAME=${PAIR%:*};
		SOURCE=${PAIR#*:};

		rm -rf ${SOURCE}.${TOOL_NAME}ed;
		ln -s /dev/full ${SOURCE}.${TOOL_NAME}ed;

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} ${SOURCE};
		expect_output "Unable to write to destination file";

		rm -f ${SOURCE}.${TOOL_NAME}ed;
	done

	# The zlib and liblzma methods depend on the build.
	rm -rf text.zcompressed;

	if run_optional_tool "Missing zlib" zcompress -1 text;
	then
		rm -f text.zcompressed;
		ln -s /dev/full text.zcompressed;

		run_tool ${EXIT_FAILURE} zcompress -1 text;
		expect_output "Unable to write to destination file";

		rm -f text.zcompressed;
	fi

	if test -f xz.lzmadecompressed || test -d xz.lzmadecompressed;
	then
		cp xz xz_full;
		ln -s /dev/full xz_full.lzmadecompressed;

		run_tool ${EXIT_FAILURE} lzmadecompress -1 xz_full;
		expect_output "Unable to write to destination file";
	fi

	for PAIR in lznt1decompress:lznt1 lzxpressdecompress:lzxpress;
	do
		run_tool ${EXIT_FAILURE} ${PAIR%:*} -t /dev/full ${PAIR#*:};
		expect_output "Unable to write to destination file";
	done

	run_tool ${EXIT_FAILURE} lzxdecompress -d 16 -t /dev/full lzx;
	expect_output "Unable to write data";

	run_tool ${EXIT_FAILURE} rc4crypt -k 536563726574 -t /dev/full text;
	expect_output "Unable to write to destination file";

	run_tool ${EXIT_FAILURE} serpentcrypt -k 80000000000000000000000000000000 -t /dev/full serpent;
	expect_output "Unable to write to destination file";

	run_tool ${EXIT_FAILURE} unabase -q text /dev/full;
	expect_output "Unable to export input";

	run_tool ${EXIT_FAILURE} unaexport -q text /dev/full;
	expect_output "Unable to export input";
}

test_other_errors()
{
	write_compressed_files;

	local TOOL_NAME;

	for TOOL_NAME in lznt1decompress lzxpressdecompress;
	do
		local SOURCE=${TOOL_NAME%decompress};

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s -1 ${SOURCE};
		expect_output "exceeds maximum";

		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s 6 -o -1 ${SOURCE};
		expect_output "Unable to seek offset";
	done

	for TOOL_NAME in fletcher32sum fletcher64sum;
	do
		run_tool ${EXIT_FAILURE} ${TOOL_NAME} -s 0 text;
		expect_output "size value is zero";
	done

	# Serpent data must be a multiple of the block size.
	write_file partial_block 0102;

	run_tool ${EXIT_FAILURE} serpentcrypt -k 80000000000000000000000000000000 partial_block;
	expect_output "Unable to decode data";

	test_checksum crc32sum text "(0xc2cd5d24)" -i 5;
	test_checksum crc64sum text "(0xc5fefcf4a5cf06b5)" -2 -i 5;

	write_file invalid_utf8 ffffffffffffffff;

	rm -f exported;

	run_tool ${EXIT_FAILURE} unaexport -q -i utf8 invalid_utf8 exported;
	expect_output "Unable to export input";

	local ENCODING;

	for ENCODING in base16 base32 base32hex base64 base64url;
	do
		rm -f decoded;

		run_tool ${EXIT_FAILURE} unabase -q -e ${ENCODING} -m decode invalid_utf8 decoded;
		expect_output "Unable to export input";
	done

	if ! is_windows;
	then
		run_tool ${EXIT_FAILURE} winshelllink;
		expect_output "Missing path";

		run_tool ${EXIT_FAILURE} winshelllink -v path;
		expect_output "WINAPI";

		run_tool ${EXIT_FAILURE} winshellfolder -v path;
		expect_output "WINAPI";

		run_tool ${EXIT_FAILURE} winregsave -1 -v key target;
		expect_output "WINAPI";

		run_tool ${EXIT_FAILURE} winregsave -2 key target;
		expect_output "WINAPI";
	fi
}

# Tests that a tool that is interrupted reports that it was aborted.
#
# The destination is a FIFO with more data than it can buffer, hence the tool
# cannot finish before the signal was sent and the FIFO is read.
test_signals()
{
	if is_windows || ! command -v mkfifo > /dev/null;
	then
		return;
	fi
	dd if=/dev/zero of=large_source bs=1024 count=1024 2> /dev/null;

	local TOOL_NAME;

	for TOOL_NAME in unabase unaexport;
	do
		rm -f fifo;
		mkfifo fifo || exit ${EXIT_FAILURE};

		"${TOOLS_DIRECTORY}/${TOOL_NAME}" -q large_source fifo > output.log 2> error.log &
		local PROCESS_IDENTIFIER=$!;

		# Opening the FIFO returns after the tool has opened it, which is
		# after the signal handler was attached.
		exec 3< fifo;

		kill -INT ${PROCESS_IDENTIFIER};

		cat <&3 > /dev/null;

		exec 3<&-;

		wait ${PROCESS_IDENTIFIER};
		local RESULT=$?;

		if test ${RESULT} -ne ${EXIT_FAILURE};
		then
			echo "Testing: ${TOOL_NAME} interrupted (FAIL) exit code: ${RESULT} != ${EXIT_FAILURE}";

			exit ${EXIT_FAILURE};
		fi
		expect_output "${TOOL_NAME}: ABORTED";
	done
}

if test -n "${SKIP_TOOLS_TESTS}";
then
	exit ${EXIT_IGNORE};
fi

if ! test -d "../src";
then
	echo "Missing tools directory: ../src";

	exit ${EXIT_FAILURE};
fi

TOOLS_DIRECTORY=`cd ../src && pwd`;

TEMPORARY_DIRECTORY="tmp_test_programs_$$";

mkdir ${TEMPORARY_DIRECTORY} || exit ${EXIT_FAILURE};

trap 'cd "${TOOLS_DIRECTORY}/../tests" 2> /dev/null; rm -rf "${TEMPORARY_DIRECTORY}"' EXIT;

cd ${TEMPORARY_DIRECTORY} || exit ${EXIT_FAILURE};

> empty_file;

for TEST_NAME in checksum_tools decompression_tools windows_decompression_tools crypt_tools mssearchdecode information_tools winapi_tools unabase unaexport liblzma_decompression libbz2_errors allocation_errors write_errors other_errors signals;
do
	test_${TEST_NAME};

	echo "Testing: ${TEST_NAME} (PASS)";
done

exit ${EXIT_SUCCESS};
