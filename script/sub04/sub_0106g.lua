SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1013-1075
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local function GetMidpoint(unit1, unit2) -- lines 1081-1095
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0106g.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  OnGameFlag(4000)
  HideParty(1, true)
  HideParty(2, true)
  local1.BOSS1 = LoadUnit(19, 67)
  local1.BOSS2 = LoadUnit(19, 38)
  local1.BOSS3 = LoadUnit(19, 38)
  local1.x, local1.y, local1.z = -4.34741, 0.5078, 13.017
  SetUnitPos(0, local1.x, local1.y, local1.z)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.BOSS1, local2 + 1.2, local3, local4 - 1.2)
  SetUnitPos(local1.BOSS2, local2 + 1.2 + 0.3, local3, local4 - 1.2 + 0)
  SetUnitPos(local1.BOSS3, local2 + 1.2 - 0.2, local3, local4 - 1.2 - 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.BOSS1, 0)
  SetUnitDir(local1.BOSS2, 0)
  SetUnitDir(local1.BOSS3, 0)
  DPRINT(1)
  RegistEnemyAnnihilationScript("/script/sub04/sub_0106h.lbn")
  DPRINT(2)
  DPRINT(3)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  DPRINT(4)
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(27)
  SetFieldBgmNo(27)
  local2, local3, local4 = GetUnitPos(local1.BOSS1)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(2)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4006)
  OnGameFlag(4007)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
