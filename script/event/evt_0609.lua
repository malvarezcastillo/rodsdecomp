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

  local1.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(160, 2)
  LoadMesData("d0609.msg")
  OnGameFlag(4000)
  ChangeMap(4, 4, 0)
  SetCameraPos(-5.5, 0, 3.225)
  Fadein(true, false, 60)
  MoveCamera(240, 0, 0, 3.225)
  WaitTime(3)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(4, 1, 0)
  SetCameraPos(-5, 0, -4)
  Fadein(true, false, 60)
  MoveCamera(240, -10.9, 0, -4)
  WaitTime(3)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(4, 0, 0)
  SetCameraPos(0.88, 0.3, -8.6)
  Fadein(true, false, 60)
  WaitTime(0.1)
  MoveCamera(260, 0.88, 0.3, -11.6)
  ChangeCameraDist(130, 260)
  DispExtraCharacter(false)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0.91, 0.3579, -11.35)
  SetUnitPos(local1.RUCIFY, 10, 0, 10)
  SetUnitPos(local1.LICIRU, 10, 0, 10)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(local1.RUCIFY, 0, 0)
  SetUnitAlpha(local1.LICIRU, 0, 0)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  WaitMoveCamera()
  WaitTime(0.5)
  Set2DEffect(true, 1)
  WaitTime(0.5)
  WaitTime(3.5)
  Set2DEffect(true, 4)
  WaitTime(1.5)
  MoveCamera(60, 0, 0, 0.5, true)
  SetUnitAlpha(0, 1, 0.5)
  MoveUnit(0, 0, 0, 0.9, true)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitPos(local1.RUCIFY, 0.91, 0.3579, -11.35)
  SetUnitAlpha(local1.RUCIFY, 1, 0.5)
  MoveUnit(local1.RUCIFY, -0.25, 0, 0.4, true)
  WaitTime(0.7)
  SetUnitPos(local1.LICIRU, 0.91, 0.3579, -11.35)
  SetUnitAlpha(local1.LICIRU, 1, 0.65)
  MoveUnit(local1.LICIRU, 0.2, 0, 0.5, true)
  SetUnitDir(0, 0)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(1)
  SetUnitDir(0, 1)
  WaitTime(1)
  SetUnitDir(0, 0)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  x, y, z = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  TurnToUnit(0, local1.RUCIFY)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetBgmVolume(48, 90)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  UnloadMesData()
  SetGameProgress(606)
  OnGameFlag(96)
  OffGameFlag(4000)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  SetBgmVolume(127, 90)
  ChangeMap(94, 0, 0)
end
