do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 993-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1009-1031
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

  local function TurnToUnit(unit, target) -- lines 1033-1063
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
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetEventMoveSpeedRate(0, 0.2)
  EventCameraMode()
  local local5, local6, local7 = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(local5, local6, local7 + -0.25)
  LoadMesData("d1002.msg")
  Fadein(true, false, 30)
  PlayBgm(12)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.RUCIFY)
  MoveCamera(60, local5, local6, local7 + -0.25)
  WaitTime(0.2)
  SetMes(1)
  WaitTime(1)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(1.5)
  SetMes(3)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  local5, local6, local7 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(50, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(5)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(0)
  MoveCamera(50, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(6)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, 0)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  local5, local6, local7 = GetUnitPos(local1.LICIRU)
  MoveCamera(120, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  TurnToUnit(0, local1.LICIRU)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(1)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  OffGameFlag(4000)
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  ChangeScript("/script/event/evt_1006.lbn")
  return
end
