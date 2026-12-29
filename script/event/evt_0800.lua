do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 994-1005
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

  local function MoveCameraToUnit(unit, duration) -- lines 1007-1009
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1011-1014
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local local5 = GetCameraDist()
  ChangeCameraDist(220)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  SetUnitPos(0, 0.95, 0.0078, -9.35)
  SetUnitPos(local1.LICIRU, 1.45, 0.0078, -9.3)
  SetUnitPos(local1.VISERUK, 0.8, 0.0078, -8.65)
  SetUnitPos(local1.RUCIFY, 1.4, 0.0078, -8.65)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.LICIRU, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  SetCameraPos(0.85, 0.0078, -5)
  LoadMesData("d0800.msg")
  WaitTime(1)
  Fadein(true, false, 60)
  ChangeCameraDist(130, 180)
  MoveCamera(180, 0.85, 0.0078, -8)
  WaitFade()
  WaitTime(1.5)
  MoveUnit(0, -0.3, 0, 1.2, true)
  MoveUnit(local1.LICIRU, -0.3, 0, 1.2, true)
  MoveUnit(local1.VISERUK, -0.2, 0, 1.2, true)
  MoveUnit(local1.RUCIFY, -0.2, 0, 1.2, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.LICIRU)
  WaitMoveUnit(local1.VISERUK)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.LICIRU, 0)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  JumpUnit(local1.LICIRU, 0.5)
  StartEmotion(local1.LICIRU, 15)
  MoveUnit(local1.LICIRU, -0.13, 0, 0.13, true)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  WaitTime(0.3)
  EndEmotion(local1.LICIRU)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  SetUnitDir(local1.LICIRU, 3)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.eff = CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.07, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  MoveCameraToUnit(local1.VISERUK, 40)
  WaitTime(0.2)
  MoveUnit(local1.VISERUK, 0.1, 0, -0.1, true)
  WaitTime(0.2)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 30)
  StartEmotion(local1.LICIRU, 2)
  WaitTime(0.25)
  JumpUnit(local1.LICIRU, 0.05)
  WaitTime(0.1)
  JumpUnit(local1.LICIRU, 0.05)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 22)
  SetMes(7)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  MoveCameraToUnit(local1.VISERUK, 30)
  WaitMoveCamera()
  SetMes(8)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  StartEmotion(local1.RUCIFY, 10)
  WaitTime(1.5)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  MoveCamera(30, -0.2, 0, -0.2, true)
  MoveUnit(local1.RUCIFY, -0.1, 0, -0.1, true)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.2)
  SetUnitDir(0, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.VISERUK, 1)
  SetMes(9)
  WaitTime(0.5)
  MoveCameraToUnit(local1.VISERUK, 30)
  SetUnitDir(local1.VISERUK, 2)
  WaitMoveCamera()
  SetMes(11)
  MoveCameraToUnit(0, 60)
  SetUnitDir(0, 1)
  SetUnitDir(local1.LICIRU, 3)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  SetGameProgress(801)
  SetMainQuestID(70)
  UnloadMesData()
  OffGameFlag(4000)
  CharCameraMode(0)
  ChangeCameraDist(local5)
  ChangeMap(94, 0, 0)
end
