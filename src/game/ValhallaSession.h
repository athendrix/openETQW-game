// SPDX-License-Identifier: MIT

#ifndef __GAME_VALHALLASESSION_H__
#define __GAME_VALHALLASESSION_H__

/*
In a Valhalla session the host program knows who is in charge and removes people itself. The
game asks the rank and decides only what it allows in the match: no passwords, kicks or bans
of its own. Elsewhere there is no such session and nothing here applies.
*/

const int SESSION_RANK_ADMIN = 2;	// and above: whoever runs the match

#if defined( __wasi__ )
// the engine's
extern "C" int VH_InSession( void );
extern "C" int VH_PlayerRank( int clientNum );	// 0 for a player, a bot or an empty slot
inline bool Session_IsActive( void ) { return VH_InSession() != 0; }
inline int Session_PlayerRank( int clientNum ) { return VH_PlayerRank( clientNum ); }
#else
inline bool Session_IsActive( void ) { return false; }
inline int Session_PlayerRank( int ) { return 0; }
#endif

#endif // __GAME_VALHALLASESSION_H__
