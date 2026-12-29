if GetJob(0) == 2 then
  ChangeScript("/script/guild/gld_jobchg_wiz.lbn")
  return
elseif GetJob(0) == 9 then
  ChangeScript("/script/guild/gld_limit_wiz.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_mgc.lbn")
  return
end
