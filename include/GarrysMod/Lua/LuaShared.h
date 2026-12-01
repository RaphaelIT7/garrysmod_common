#pragma once

#define GMOD_LUASHARED_INTERFACE "LUASHARED003"

#include <cstdint>
#include <string>
#include <vector>

class LuaClientDatatableHook;
class IGet;

#if __has_include("Bootil/Bootil.h")
#include "Bootil/Bootil.h"
#else
namespace Bootil
{
	class Buffer
	{
	public:
		virtual ~Buffer();
		virtual void Clear();
		virtual bool EnsureCapacity( uint64_t iSize );

	protected:
		void* m_pData;
		uint64_t m_iSize;
		uint64_t m_iPos;
		uint64_t m_iWritten;
	};

	class AutoBuffer : public Buffer
	{
	public:
		virtual ~AutoBuffer();
		virtual void Clear();
		virtual bool EnsureCapacity( uint64_t iSize );
	};
}
#endif

namespace GarrysMod
{
	namespace Lua
	{
		class ILuaInterface;

		namespace State
		{
			enum
			{
				CLIENT = 0,
				SERVER,
				MENU
			};

			static const char *Name[] = {
				"client",
				"server",
				"menu",
				nullptr
			};
		}

		struct LuaFile
		{
			~LuaFile();
			int time;
			std::string name;
			std::string source;
			std::string contents;
			Bootil::AutoBuffer compressed;
			unsigned int timesloadedserver;
			unsigned int timesloadedclient;
		};

		struct LuaFindResult
		{
			std::string fileName;
			bool isFolder;
		};

		class ILuaShared
		{
		public:
			virtual ~ILuaShared( ) = 0;
			virtual void Init( void *( *interfaceFactory )( const char *, int * ), bool isDedicated, IGet *pGet ) = 0;
			virtual void Shutdown( ) = 0;
			virtual void DumpStats( ) = 0;
			// bJIT is deprecated / once had function and now doesn't
			virtual ILuaInterface *CreateLuaInterface( unsigned char realm, bool bJIT ) = 0;
			virtual void CloseLuaInterface( ILuaInterface *luaInterface ) = 0;
			virtual ILuaInterface *GetLuaInterface( unsigned char realm ) = 0;
			virtual LuaFile *LoadFile( const std::string &path, const std::string &pathId, bool fromDatatable, bool fromFile ) = 0;
			virtual LuaFile *GetCache( const std::string &fileName ) = 0;
			virtual void MountLua( const char *pathID ) = 0;
			virtual void MountLuaAdd( const char *file, const char *pathID ) = 0;
			virtual void UnMountLua( const char *pathID ) = 0;
			virtual void SetFileContents( const char *pszFileName, const char *pszPathID ) = 0;
			virtual void SetLuaFindHook( LuaClientDatatableHook *hook ) = 0;
			virtual void FindScripts( const std::string &path, const std::string &pathID, std::vector<LuaFindResult> &outPut ) = 0;
			virtual const char *GetStackTraces( ) = 0;
			virtual void InvalidateCache( const std::string &fileName ) = 0;
			virtual void EmptyCache( ) = 0;
			virtual bool ScriptExists( const std::string &file, const std::string &path, bool bFromDatatable ) = 0;
		};
	}
}
