#pragma once

#define GMOD_LUASHARED_INTERFACE "LUASHARED003"

#include <string>
#include <vector>

class LuaClientDatatableHook;
class IGet;

namespace Bootil
{
	struct AutoBuffer
	{
		void *m_pData;
		unsigned int m_iSize;
		unsigned int m_iPos;
		unsigned int m_iWritten;
	};
}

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
#ifdef WIN32
			std::string name;
			std::string source;
			std::string contents;
#else
			const char *name;
			const char *source;
			const char *contents;
#endif
			Bootil::AutoBuffer compressed;
#ifndef WIN32
			int _unused; // never read or written to?
#endif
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
