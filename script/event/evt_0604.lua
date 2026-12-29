do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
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

  local function GetMidpoint(unit1, unit2) -- lines 1059-1071
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1075-1097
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

  local function TurnToUnit(unit, target) -- lines 1099-1129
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
  ChangeCameraDist(120)
  HideParty(1, true)
  HideParty(2, true)
  WaitFrame(30)
  DeleteAllEnemy()
  LoadMesData("d0604.msg")
  OnGameFlag(4000)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(0, -0.65, 2.0078, -11.1)
  SetUnitPos(local1.RUCIFY, -0.78, 2.0078, -10.5)
  SetUnitPos(local1.LICIRU, -1.11, 2.0078, -10.8)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  EventCameraMode()
  SetCameraPos(-0.78, 2.0078, -8)
  MoveCamera(420, -0.78, 2.0078, -11)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitTime(3.5)
  Set2DEffect(true, 4)
  WaitMoveCamera()
  WaitTime(1)
  local local6, local7, local8 = GetUnitPos(local1.LICIRU)
  MoveCamera(20, local6 + 0.1, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 16)
  WaitTime(1.2)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  JumpUnit(local1.LICIRU, 0.4)
  SetMes(0)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -0.1, 0, -0.1, true)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(local1.RUCIFY, local1.LICIRU)
  MoveCamera(20, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 29)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(0, local1.LICIRU)
  MoveCamera(20, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 29, 1)
  WaitTime(1.5)
  TurnToUnit(local1.LICIRU, local1.RUCIFY)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(local1.RUCIFY, local1.LICIRU)
  MoveCamera(20, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(40, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, 0)
  StartAutoEmotion(local1.LICIRU, 29, 1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  OffGameFlag(4000)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  OnGameFlag(19)
  ChangeCameraDist(local1.camera)
  Fadein(true, true, 60)
  WaitFade()
end
