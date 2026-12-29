do
  local local1 = {}

  local function local2(arg1, arg2) -- lines 993-1005
    local1.a, local1.b, local1.c = GetUnitPos(arg1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function local3(arg3, arg4) -- lines 1009-1031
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
    local1.jx, local1.jy, local1.jz = GetUnitOffset(arg3)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * arg4
      SetUnitOffset(arg3, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function local4(arg5, arg6) -- lines 1033-1063
    local1.x1, local1.y1, local1.z1 = GetUnitPos(arg5)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(arg6)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(arg5, 1)
      else
        SetUnitDir(arg5, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(arg5, 2)
    else
      SetUnitDir(arg5, 3)
    end
  end

  local1.camera = GetCameraDist()
  ChangeMap(32, 3, 0)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(0, false)
  HideParty(1, true)
  HideParty(2, true)
  local local5 = LoadUnit(2, 1, 0)
  local local6 = LoadUnit(4, 19, 0)
  SetUnitPos(0, 4.5, 0.0078, -1.2)
  SetUnitPos(local6, 4.3, 0.0078, -0.9)
  SetUnitPos(local5, 4.7, 0.0078, -0.9)
  SetUnitDir(0, 5)
  SetUnitDir(local5, 3)
  SetUnitDir(local6, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local5)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local6)
  EventCameraMode()
  SetCameraPos(4.5, 0.0078, -1.7)
  LoadMesData("d1000.msg")
  SetEventMoveSpeedRate(0, 0.5)
  PlayBgm(12)
  Fadein(true, false, 120)
  MoveCamera(120, 0, 0, 0.5, true)
  WaitFade()
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, 0.1, 0, -0.1, true)
  MoveCamera(30, 0.1, 0, -0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCamera(30, 4.3, 0.0078, -1.15)
  WaitMoveCamera()
  StartEmotion(local6, 10)
  WaitTime(1.5)
  EndEmotion(local6)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local5)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.3)
  local4(0, local5)
  WaitTime(0.3)
  local1.x, local1.y, local1.z = local2(0, local5)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(4)
  WaitTime(0.3)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(5)
  WaitTime(0.3)
  SetUnitDir(0, 2)
  WaitTime(0.3)
  SetMes(6)
  WaitTime(1.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  SetMainQuestID(83)
  UnloadUnit(local5)
  UnloadUnit(local6)
  OffGameFlag(4000)
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  SetFieldBgmNo(12)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  ChangeScript("/script/event/evt_1004.lbn")
  return
end
