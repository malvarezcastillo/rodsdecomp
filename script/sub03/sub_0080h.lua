SetBgmVolume(0, 90)
Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1007-1069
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

  local function GetMidpoint(unit1, unit2) -- lines 1073-1087
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0080h.msg")
  OnGameFlag(4000)
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, 4.04, 0.0078, -3.372)
  SetUnitDir(0, 3)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  HideParty(1, true)
  HideParty(2, true)
  DPRINT("before setting camera")
  local1.BOSS = LoadUnit(19, 62)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.BOSS, local2 - 0.4, local3, local4 - 0.2)
  SetUnitDir(local1.BOSS, 2)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.BOSS)
  SetCameraPos(local2, local3, local4 + -0.25)
  WaitTime(0.5)
  OnGameFlag(4001)
  Fadein(true, false, 60)
  PlayBgm(8)
  SetFieldBgmNo(8)
  SetUnitMotion(local1.BOSS, 8)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitFade()
  SetUnitAlpha(local1.BOSS, 0, 1)
  WaitUnitAlpha(local1.BOSS)
  UnloadUnit(local1.BOSS)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1610)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
