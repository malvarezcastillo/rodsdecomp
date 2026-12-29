local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 15 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 1 or GetChrType(2) ~= -1 and GetJob(2) == 15 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 1 then
  local1 = true
end
if CheckGameFlag(1861) == true and CheckGameFlag(1864) == false then
  OffGameFlag(1860)
  OffGameFlag(1862)
  OffGameFlag(1863)
  OnGameFlag(1864)
end
if CheckGameFlag(1864) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 100 then
    ChangeScript("/script/sub04/sub_0100d.lbn")
    return
  elseif CheckGameFlag(1862) == true and CheckGameFlag(1860) == false and local1 == false then
    ChangeScript("/script/sub04/sub_0100f.lbn")
    return
  elseif CheckGameFlag(1859) == true and CheckGameFlag(1860) == false and local1 == false then
    ChangeScript("/script/sub04/sub_0100f.lbn")
    return
  elseif CheckGameFlag(1860) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub04/sub_0100d.lbn")
    return
  elseif CheckGameFlag(1863) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub04/sub_0100k.lbn")
      return
    else
      ChangeScript("/script/sub04/sub_0100d.lbn")
      return
    end
  elseif CheckGameFlag(1859) == true and CheckGameFlag(1860) == true then
    ChangeScript("/script/sub04/sub_0100d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub04/sub_0100i.lbn")
    return
  else
    ChangeScript("/script/sub04/sub_0100f.lbn")
    return
  end
elseif CheckGameFlag(1861) == true then
  ChangeScript("/script/sub04/sub_0100f.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 100 then
  ChangeScript("/script/sub04/sub_0100d.lbn")
  return
elseif CheckGameFlag(1862) == true and CheckGameFlag(1860) == false and local1 == false then
  ChangeScript("/script/sub04/sub_0100f.lbn")
  return
elseif CheckGameFlag(1859) == true and CheckGameFlag(1860) == false and local1 == false then
  ChangeScript("/script/sub04/sub_0100f.lbn")
  return
elseif CheckGameFlag(1860) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub04/sub_0100d.lbn")
  return
elseif CheckGameFlag(1863) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub04/sub_0100c.lbn")
    return
  else
    ChangeScript("/script/sub04/sub_0100d.lbn")
    return
  end
elseif CheckGameFlag(1859) == true and CheckGameFlag(1860) == true then
  ChangeScript("/script/sub04/sub_0100d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub04/sub_0100e.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0100f.lbn")
  return
end
