Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1011-1073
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

  local function GetMidpoint(unit1, unit2) -- lines 1079-1093
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1097-1109
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  LoadMesData("s0054h.msg")
  local local8 = LoadUnit(19, 40)
  local local9 = LoadUnit(19, 40)
  local local10 = LoadUnit(19, 40)
  SetUnitDisp(local8, false)
  SetUnitDisp(local9, false)
  SetUnitDisp(local10, false)
  SetUnitAlpha(local8, 0, 1)
  SetUnitAlpha(local9, 0, 1)
  SetUnitAlpha(local10, 0, 1)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  HideParty(1, true)
  HideParty(2, true)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(0, 3.877686, 0.5078, -7.9377)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.VISERUK, local2 + 0.2, local3, local4 + 0.1)
  SetUnitPos(local8, local2 + 0.6, local3, local4 - 0.3)
  SetUnitPos(local9, local2 + 0.8, local3, local4 + 0)
  SetUnitPos(local10, local2 + 0.6, local3, local4 + 0.3)
  SetUnitDir(0, 1)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local8, 0)
  SetUnitDir(local9, 0)
  SetUnitDir(local10, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  RegistEnemyAnnihilationScript("/script/sub02/sub_0054i.lbn")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.VISERUK)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.3)
  SetUnitDir(local1.VISERUK, 0)
  WaitTime(0.3)
  SetUnitDir(local1.VISERUK, 2)
  WaitTime(0.3)
  SetUnitDir(local1.VISERUK, 1)
  WaitTime(0.8)
  SetUnitDir(0, 1)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.8)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitDir(0, 2)
  WaitTime(0.3)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  ChangeCameraDist(130, 30)
  WaitTime(0.5)
  WaitTime(0.2)
  SetMes(4)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  MoveCameraBetween(local9, 0, 40)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  SetUnitDisp(local8, true)
  SetUnitDisp(local9, true)
  SetUnitDisp(local10, true)
  SetUnitAlpha(local8, 1, 1.5)
  SetUnitAlpha(local9, 1, 1.5)
  SetUnitAlpha(local10, 1, 1.5)
  WaitTime(0.5)
  SetUnitDir(0, 6)
  WaitUnitAlpha(local8)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  WaitTime(1)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadUnit(local1.VISERUK)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 30)
  WaitFade()
  OffGameFlag(4000)
end
