Fadeout(true, true, 0, 60)
StopBgm(120)
WaitFrame(120)
WaitFade()
OnGameFlag(4001)
OnGameFlag(4000)
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1017-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1033-1089
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function JumpUnit(unit, height) -- lines 1093-1115
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1117-1147
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitFrame(30)
  DeleteAllEnemy()
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  LoadMesData("d0606.msg")
  OnGameFlag(4000)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(0, 7.5, 0.5078, 7.53)
  SetUnitPos(local1.RUCIFY, 7.94, 0.5078, 7.23)
  SetUnitPos(local1.LICIRU, 7.61, 0.5078, 7)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  EventCameraMode()
  SetCameraPos(7.64, 0.5078, 7)
  WaitTime(2)
  Fadein(true, false, 60)
  PlayBgm(13)
  WaitFade()
  WaitTime(1)
  local local6, local7, local8 = GetUnitPos(local1.LICIRU)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  PlaySe(4, 127)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 36)
  PlaySe(55)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  local6, local7, local8 = GetUnitPos(local1.RUCIFY)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 7, 1)
  PlaySe(41)
  JumpUnit(local1.RUCIFY, 0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  local6, local7, local8 = GetUnitPos(0)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  MoveUnit(0, -0.6, 0, 1, true)
  MoveUnit(local1.LICIRU, -0.6, 0, 1, true)
  MoveUnit(local1.RUCIFY, -0.6, 0, 1, true)
  StopBgm(60)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  HideParty(1, false)
  HideParty(2, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  SetGameProgress(603)
  SetMainQuestID(63)
  UnloadMesData()
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  AddItem(22, 6, 1)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PlayBgm(6)
  SetFieldBgmNo(6)
  Fadein(true, true, 60)
  WaitFade()
end
