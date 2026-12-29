local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 16 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 16 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
if CheckGameFlag(1853) == true and CheckGameFlag(1856) == false then
  OffGameFlag(1852)
  OffGameFlag(1854)
  OffGameFlag(1855)
  OnGameFlag(1856)
end
if CheckGameFlag(1856) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 99 then
    ChangeScript("/script/sub04/sub_0099d.lbn")
    return
  elseif CheckGameFlag(1854) == true and CheckGameFlag(1852) == false and local1 == false then
    ChangeScript("/script/sub04/sub_0099b.lbn")
    return
  elseif CheckGameFlag(1851) == true and CheckGameFlag(1852) == false and local1 == false then
    ChangeScript("/script/sub04/sub_0099b.lbn")
    return
  elseif CheckGameFlag(1852) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub04/sub_0099d.lbn")
    return
  elseif CheckGameFlag(1855) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub04/sub_0099k.lbn")
      return
    else
      ChangeScript("/script/sub04/sub_0099d.lbn")
      return
    end
  elseif CheckGameFlag(1851) == true and CheckGameFlag(1852) == true then
    ChangeScript("/script/sub04/sub_0099d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub04/sub_0099i.lbn")
    return
  else
    ChangeScript("/script/sub04/sub_0099b.lbn")
    return
  end
elseif CheckGameFlag(1853) == true then
  ChangeScript("/script/sub04/sub_0099b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 99 then
  ChangeScript("/script/sub04/sub_0099d.lbn")
  return
elseif CheckGameFlag(1854) == true and CheckGameFlag(1852) == false and local1 == false then
  ChangeScript("/script/sub04/sub_0099f.lbn")
  return
elseif CheckGameFlag(1851) == true and CheckGameFlag(1852) == false and local1 == false then
  ChangeScript("/script/sub04/sub_0099f.lbn")
  return
elseif CheckGameFlag(1852) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub04/sub_0099d.lbn")
  return
elseif CheckGameFlag(1855) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub04/sub_0099c.lbn")
    return
  else
    ChangeScript("/script/sub04/sub_0099d.lbn")
    return
  end
elseif CheckGameFlag(1851) == true and CheckGameFlag(1852) == true then
  ChangeScript("/script/sub04/sub_0099d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub04/sub_0099e.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0099f.lbn")
  return
end
