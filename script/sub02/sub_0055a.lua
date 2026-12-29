do
  local local1 = {}

  local function local2(arg1, arg2) -- lines 999-1003
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 - 0.15 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1007-1019
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function local4(arg6, arg7, arg8, arg9) -- lines 1023-1129
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    local1.aa, local1.y, local1.cc = GetUnitPos(arg7)
    local1.aaa, local1.y, local1.ccc = GetUnitPos(arg8)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(arg9, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1133-1139
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1143-1179
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  if SearchUnitID(20, GetGuildKafra()) ~= -1 then
    UnloadUnit(SearchUnitID(20, GetGuildKafra()))
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  DispExtraCharacter(false)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  local1.OYAKATA = LoadUnit(21, 94, 0)
  UnloadParts(local1.RUCIFY, 4)
  UnloadParts(local1.RUCIFY, 3)
  UnloadParts(local1.OYAKATA, 4)
  UnloadParts(local1.OYAKATA, 3)
  UnloadParts(local1.LICIRU, 4)
  UnloadParts(local1.LICIRU, 3)
  UnloadParts(0, 4)
  UnloadParts(0, 3)
  local1.x, local1.y, local1.z = -0.46, 0.0078, 0.8
  SetUnitPos(local1.OYAKATA, local1.x + 0, local1.y, local1.z + 0)
  SetUnitPos(local1.RUCIFY, local1.x - 0.3 + 0.1, local1.y, local1.z - 0.3 - 0.1)
  SetUnitPos(local1.LICIRU, local1.x - 0.3 - 0.1, local1.y, local1.z - 0.3 + 0.1)
  local1.x, local1.y, local1.z = 0.34, 0.0078, 1.4
  SetUnitPos(0, 0.65, 0.0078, 1.7)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.OYAKATA, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("親方", "Boss　", "Boss　", local1.OYAKATA)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  LoadMesData("s0055.msg")
  SetUnitAlpha(0, 0, 0.03333333333333333)
  WaitTime(0.03333333333333333)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.OYAKATA, 22)
  SetUnitAlpha(0, 1, 0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.6)
  MoveUnit(0, local1.x + 0, local1.y, local1.z + 0)
  WaitMoveUnit(0)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  WaitTime(0.5)
  local2(local1.OYAKATA, 60)
  WaitMoveCamera()
  WaitTime(0.7)
  EndEmotion(local1.OYAKATA)
  SetUnitDir(local1.OYAKATA, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.OYAKATA, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(70, 0.2, 0, 0.2, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OYAKATA)
  SetEventMoveSpeedRate(0, 0.6)
  MoveUnit(0, local1.x + 0.3, local1.y, local1.z + 0.3)
  WaitMoveUnit(0)
  WaitTime(0.8)
  SetUnitDir(0, 0)
  WaitTime(0.8)
  SetUnitDir(0, 7)
  WaitTime(0.3)
  SetUnitDir(0, 3)
  WaitTime(0.3)
  SetUnitDir(0, 4)
  WaitTime(0.3)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  SetCameraPos(1.2, 0.0078, -0.04999999999999999)
  MoveCamera(200, 0.9, 0.0078, -1.25)
  SetUnitDisp(local1.LICIRU, false)
  Fadein(true, false, 30)
  WaitFrame(170)
  Fadeout(true, false, 0, 30)
  WaitFade()
  StartEmotion(0, 10)
  SetCameraPos(-1.5, 0.0078, -0.85)
  MoveCamera(200, -1.5, 0.0078, -0.45)
  Fadein(true, false, 30)
  WaitFrame(170)
  Fadeout(true, false, 0, 30)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 - 0.5)
  SetUnitDisp(local1.LICIRU, true)
  local2(0, 1)
  SetUnitDir(0, 7)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.OYAKATA, 22)
  local2(local1.OYAKATA, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.OYAKATA, 0.6)
  MoveUnit(local1.OYAKATA, 0.65, 0.0078, 1.7)
  MoveCamera(60, 0.2, 0, 0.2, true)
  WaitTime(0.3)
  SetEventMoveSpeedRate(0, 0)
  SetUnitDir(0, 0)
  MoveUnitBy(0, 0.1, -0.1, 30)
  SetUnitDir(0, 1)
  SetEventMoveSpeedRate(0, 0.6)
  WaitMoveUnit(local1.OYAKATA)
  EndEmotion(local1.OYAKATA)
  UnloadUnit(local1.OYAKATA)
  WaitTime(0.5)
  local2(0, 45)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(60, -0.2, 0, -0.2, true)
  StartEmotion(local1.RUCIFY, 15)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  MoveUnit(local1.RUCIFY, local1.x - 0.2, local1.y, local1.z - 0.4)
  MoveUnit(local1.LICIRU, local1.x - 0.4, local1.y, local1.z - 0.2)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  EndEmotion(local1.RUCIFY)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 5)
  PlaySe(55)
  SetMes(5)
  WaitTime(0.5)
  StartEmotion(0, 5)
  PlaySe(55)
  SetMes(6)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.RUCIFY)
  SetUnitDir(local1.LICIRU, 2)
  MoveCameraBetween(local1.LICIRU, local1.RUCIFY, 20)
  StartEmotion(local1.LICIRU, 2, 96, true)
  SetMes(7)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 0)
  local4(0, local1.LICIRU, local1.RUCIFY, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(8)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  local1.KISIDAN = LoadUnit(20, 36)
  SetUnitPos(local1.KISIDAN, 0.65, 0.0078, 1.7)
  SetUnitAlpha(local1.KISIDAN, 0, 0.03333333333333333)
  StopBgm(60)
  MoveCamera(30, 0.35000000000000003, 0.0078, 1.15)
  WaitMoveCamera()
  SetUnitAlpha(local1.KISIDAN, 1, 0.5)
  RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.KISIDAN)
  MoveUnit(local1.KISIDAN, -0.2, 0, -0.2, true)
  SetMes(9)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(0, 1)
  local2(0, 20)
  WaitMoveCamera()
  StartAutoEmotion(local1.RUCIFY, 0, 1, 96, true)
  StartAutoEmotion(local1.LICIRU, 0, 1, 96, true)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  PlayBgm(9)
  MoveCamera(60, 0.2, 0, 0.3, true)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.8)
  MoveUnit(local1.RUCIFY, 0.5, 0, 0.4, true)
  MoveUnit(local1.LICIRU, 0.4, 0, 0.5, true)
  SetEventMoveSpeedRate(local1.KISIDAN, 0.3)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  local2(local1.RUCIFY, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(13)
  WaitTime(0.5)
  local2(local1.KISIDAN, 20)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(14)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.KISIDAN, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 15)
  SetMesAsync(18)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitMes()
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  local2(local1.KISIDAN, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  local2(0, 30)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(20)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.KISIDAN, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  local2(local1.KISIDAN, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.KISIDAN, 0.4)
  MoveUnit(local1.KISIDAN, 0.65, 0.0078, 1.7)
  WaitMoveUnit(local1.KISIDAN)
  SetUnitAlpha(local1.KISIDAN, 0, 0.5)
  WaitTime(0.5)
  UnloadUnit(local1.KISIDAN)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OnGameFlag(1944)
  SetMainQuestID(58)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  ChangeMap(6, 0, 0)
  Fadein(true, true, 60)
  WaitFade()
end
