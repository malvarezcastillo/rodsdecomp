do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 995-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1011-1033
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

  local function TurnToUnit(unit, target) -- lines 1035-1065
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

  local function PlacePartyNearHero() -- lines 1069-1131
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

  local1.camera = GetCameraDist()
  ChangeMap(32, 3, 0)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(0, false)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 4.73, 0.0078, -1.44)
  SetUnitPos(local1.LICIRU, 4.4, 0.0078, -1.22)
  SetUnitPos(local1.RUCIFY, 4.96, 0.0078, -0.98)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetEventMoveSpeedRate(0, 0.2)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  LoadMesData("d1003.msg")
  SetEventMoveSpeedRate(local1.LICIRU, 0.3)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(120, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(1)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  MoveCamera(60, 0.1, 0, 0.2, true)
  MoveUnit(local1.LICIRU, 0.1, 0, 0.2, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.2)
  SetMes(3)
  WaitTime(1)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(4)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(50, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(5)
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(90, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  StopBgm(120)
  SetMes(6)
  WaitMoveCamera()
  TurnToUnit(0, local1.RUCIFY)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 29, 1)
  WaitTime(1.5)
  SetMes(8)
  WaitTime(1)
  SetMes(9)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(120, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1.5)
  PlayBgm(16, 0)
  SetBgmVolume(127, 120)
  SetMes(10)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 5)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(1)
  SetMes(12)
  WaitTime(0.5)
  ChangeCameraDist(120, 60)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.3)
  TurnToUnit(0, local1.LICIRU)
  WaitTime(0.5)
  TurnToUnit(0, local1.RUCIFY)
  WaitTime(0.3)
  SetMes(14)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(15)
  WaitTime(1)
  SetMes(16)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitDir(0, 5)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(1.5)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetGameProgress(1100)
  UnloadMesData()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  OffGameFlag(4000)
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  DispMapModel(1, false)
  PlayBgm(7)
  SetFieldBgmNo(7)
  Fadein(true, true, 60)
  WaitFade()
end
