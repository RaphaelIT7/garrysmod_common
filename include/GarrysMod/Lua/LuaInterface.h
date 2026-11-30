#pragma once

#include <string>

#include "LuaBase.h"
#include "SourceCompat.h"
#include <list>
#include "tier1/utlstack.h"

namespace Bootil
{
	class Buffer;
}

#define LUA_MAX_TEMP_OBJECTS 32
#define LUA_MAX_RETURN_OBJECTS 4

struct lua_Debug;
class CCommand;
class Color;
class ConVar;
class ConCommand;

namespace GarrysMod
{
	namespace Lua
	{
		class ILuaGameCallback;
		class ILuaObject;

		// A Threaded call that can be added to any ILuaInterface for callbacks or any other use case like Think hooks.
		// NOTE: The ILuaThreadedCall is NEVER deleted by the Interface, you yourself have to decide when to delete it.
		//       You should ONLY delete it inside of the Done or OnShutdown function!
		class ILuaInterface;
		abstract_class ILuaThreadedCall {
		public:
			virtual ~ILuaThreadedCall() = default;

			// Called every frame, to check if the call is done. Return true to mark them as done.
			// NOTE: Don't call AddThreadedCall from inside here as it could break the iteration that the ILuaInterface is internally doing while calling this.
			virtual bool IsDone() = 0;

			// Called once after the it was marked as done, inside of here you should do cleanup
			virtual void Done(ILuaInterface* LUA) = 0;

			// Called from CLuaInterface::ShutdownThreadedCalls when the Lua Interface is closing.
			// Cancel whatever you were doing and shut down.
			virtual void OnShutdown() = 0;
		};

		class ILuaInterface : public ILuaBase
		{
		public:
			virtual bool Init( ILuaGameCallback *, bool ) = 0;
			virtual void Shutdown( ) = 0;
			virtual void Cycle( ) = 0;
			virtual ILuaObject *Global( ) = 0;
			virtual ILuaObject *GetObject( int index ) = 0;
			virtual void PushLuaObject( ILuaObject *obj ) = 0;
			virtual void PushLuaFunction( CFunc func ) = 0;
			virtual void RemoveThisFunction( const char *err, int index ) = 0; // Formerly named LuaError
			virtual void TypeError( const char *name, int index ) = 0;
			virtual void CallInternal( int args, int rets ) = 0;
			virtual void CallInternalNoReturns( int args ) = 0;
			virtual bool CallInternalGetBool( int args ) = 0;
			virtual const char *CallInternalGetString( int args ) = 0;
			virtual bool CallInternalGet( int args, ILuaObject *obj ) = 0;
			virtual void NewGlobalTable( const char *name ) = 0;
			virtual ILuaObject *NewTemporaryObject( ) = 0;
			virtual bool isUserData( int index ) = 0;
			virtual ILuaObject *GetMetaTableObject( const char *name, int type ) = 0;
			virtual ILuaObject *GetMetaTableObject( int index ) = 0;
			virtual ILuaObject *GetReturn( int index ) = 0;
			virtual bool IsServer( ) = 0;
			virtual bool IsClient( ) = 0;
			virtual bool IsMenu( ) = 0;
			virtual void DestroyObject( ILuaObject *obj ) = 0;
			virtual ILuaObject *CreateObject( ) = 0;
			virtual void SetMember( ILuaObject *table, ILuaObject *key, ILuaObject *value ) = 0;
			virtual ILuaObject *GetNewTable( ) = 0;
			virtual void SetMember( ILuaObject *table, float key ) = 0;
			virtual void SetMember( ILuaObject *table, float key, ILuaObject *value ) = 0;
			virtual void SetMember( ILuaObject *table, const char *key ) = 0;
			virtual void SetMember( ILuaObject *table, const char *key, ILuaObject *value ) = 0;
			virtual void SetType( unsigned char ) = 0;
			virtual void PushLong( long num ) = 0;
			virtual int GetFlags( int index ) = 0;
			virtual bool FindOnObjectsMetaTable( int objIndex, int keyIndex ) = 0;
			virtual bool FindObjectOnTable( int tableIndex, int keyIndex ) = 0;
			virtual void SetMemberFast( ILuaObject *table, int keyIndex, int valueIndex ) = 0;
			virtual bool RunString( const char *filename, const char *path, const char *stringToRun, bool run, bool showErrors ) = 0;
			virtual bool IsEqual( ILuaObject *objA, ILuaObject *objB ) = 0;
			virtual void Error( const char *err ) = 0;
			virtual const char *GetStringOrError( int index ) = 0;
			virtual bool RunLuaModule( const char *name ) = 0;
			virtual bool FindAndRunScript( const char *filename, bool run, bool showErrors, const char *stringToRun, bool noReturns ) = 0;
			virtual void SetPathID( const char *pathID ) = 0;
			virtual const char *GetPathID( ) = 0;
			virtual void ErrorNoHalt( const char *fmt, ... ) = 0;
			virtual void Msg( const char *fmt, ... ) = 0;
			virtual void PushPath( const char *path ) = 0;
			virtual void PopPath( ) = 0;
			virtual const char *GetPath( ) = 0;
			virtual int GetColor( int index ) = 0;
			virtual void PushColor( Color color ) = 0;
			virtual int GetStack( int level, lua_Debug *dbg ) = 0;
			virtual int GetInfo( const char *what, lua_Debug *dbg ) = 0;
			virtual const char *GetLocal( lua_Debug *dbg, int n ) = 0;
			virtual const char *GetUpvalue( int funcIndex, int n ) = 0;
			virtual bool RunStringEx( const char *filename, const char *path, const char *stringToRun, bool run, bool printErrors, bool dontPushErrors, bool noReturns ) = 0;
			virtual size_t GetDataString( int index, const char **str ) = 0;
			virtual void ErrorNoHaltStack( const char *fmt, ... ) = 0;
			// Returns "<nowhere>" if nothing was found.
			virtual const char *GetCurrentLocation( ) = 0;
			virtual void MsgColour( const Color &col, const char *fmt, ... ) = 0;
			// outStr is set to "!UNKNOWN" if it couldn't be found.
			virtual void GetCurrentFile( std::string &outStr ) = 0;
			virtual bool CompileString( Bootil::Buffer &dumper, const std::string &stringToCompile ) = 0;
			virtual bool CallFunctionProtected( int, int, bool ) = 0;
			virtual void Require( const char *name ) = 0;
			virtual const char *GetActualTypeName( int type ) = 0;
			virtual void PreCreateTable( int arrelems, int nonarrelems ) = 0;
			virtual void PushPooledString( int index ) = 0;
			virtual const char *GetPooledString( int index ) = 0;
			// IMPORTANT: This function isn't thread-safe!
			virtual int AddThreadedCall( ILuaThreadedCall *call ) = 0; // NOTE: Returns the number of queried threaded calls.
			virtual void AppendStackTrace( char *, unsigned int ) = 0;
			virtual ConVar *CreateConVar( const char *name, const char *defaultValue, const char *helpString, int flags ) = 0;
			virtual ConCommand *CreateConCommand( const char *name, const char *helpString, int flags, void ( *callback )( const CCommand & ), int ( *completionFunc )( const char *, char ( * )[128] ) ) = 0;
			virtual const char *CheckStringOpt( int iStackPos, const char *def ) = 0;
			virtual double CheckNumberOpt( int iStackPos, double def ) = 0;
			virtual int RegisterMetaTable( const char *name, ILuaObject *tbl ) = 0;
			virtual void FormatError( const char *fmt, ... ) = 0;
			virtual const char *GetStringSized( int iStackPos, size_t *iOutLen ) = 0;
			virtual void PushStringSized( const char *val, size_t iLen ) = 0;
		};

		class CLuaInterface : public ILuaInterface
		{
		public:
			inline ILuaGameCallback *GetLuaGameCallback( ) const
			{
				return m_pGameCallback;
			}

			inline void SetLuaGameCallback( ILuaGameCallback *callback )
			{
				m_pGameCallback = callback;
			}

			inline ILuaObject *GetStringPool( ) const
			{
				return m_pStringPool;
			}

		private:
			struct Path
			{
				char path[MAX_PATH];
			};

			int m_nLuaErrorReporter = -1; // Always 1 since it's always the first registry reference.
			CUtlStack<Path> m_CurrentPaths;
			std::list<ILuaThreadedCall*> m_pThreadedCalls;
			ILuaObject* m_ProtectedFunctionReturns[LUA_MAX_RETURN_OBJECTS] = {nullptr};
			ILuaObject* m_TempObjects[LUA_MAX_TEMP_OBJECTS] = {nullptr};
			unsigned char m_iRealm = (unsigned char)2; // CLIENT = 0, SERVER = 1, MENU = 2
			ILuaGameCallback* m_pGameCallback = nullptr;
			char m_sPathID[32] = "LuaMenu"; // lsv, lsc or LuaMenu
			int m_iCurrentTempObject = 0;
			ILuaObject* m_pGlobal = nullptr;
			ILuaObject* m_pStringPool = nullptr;
			// But wait, theres more. In the next fields the metatables objects are saved but idk if it just has a field for each metatable or if it uses a map.
			unsigned char m_iMetaTableIDCounter = Type::COUNT;
			// Max number of metatables
			static inline constexpr unsigned char MAX_METATABLES = 255; // Could use this but would be overkill: std::numeric_limits<decltype(m_iMetaTableIDCounter)>::max();
			ILuaObject* m_pMetaTables[MAX_METATABLES] = {nullptr}; // Their index is based off their type. means m_MetaTables[Type::Entity] returns the Entity metatable.
		};
	}
}